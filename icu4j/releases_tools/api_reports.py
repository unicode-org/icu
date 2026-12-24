#!/usr/bin/env python3 -B
#
# Copyright (C) 2026 and later: Unicode, Inc. and others.
# License & terms of use: http://www.unicode.org/copyright.html

# Formatting:
# python -m pyink --pyink --pyink-indentation 2 -l 80 api_reports.py

"""This script generates the Java API change reports."""

import os
import re
import sys
import xml.etree.ElementTree as ET

# Make this work without defining PYTHONPATH
sys.path.append("../tools/py")
sys.dont_write_bytecode = True
# codestyle also complains about this one, but I don't know how to disable
# pylint: disable=wrong-import-position
from libs import icudirs
from libs import icufs
from libs import iculog
from libs import icuproc

# Version update!
# WARNING: `artifact_version` must match the version in the current `pom.xml`
# files, including the `-SNAPSHOT` if it is there.
# Should match what this command shows:
#   mvn help:evaluate -Dexpression=project.version -q -DforceStdout
artifact_version = None
github_rel_version = None
api_report_version = None
api_report_prev_version = None
out_dir = "target"
lib_dir = os.path.join(out_dir, "lib")


def init_versions():
  global artifact_version
  global github_rel_version
  global api_report_version
  global api_report_prev_version

  iculog.title("Read icu4j versions from the root pom.xml")
  icu_dir = icudirs.icu_dir()
  tree = ET.parse(os.path.join(icu_dir, "pom.xml"))
  root = tree.getroot()
  # for child in root.iter("{http://maven.apache.org/POM/4.0.0}version"):
  #  print(child.tag, child.attrib, child.text)
  version_children = root.findall("{http://maven.apache.org/POM/4.0.0}version")
  if len(version_children) != 1:
    iculog.failure("Error, I can't find version in the root pom.xml!")
  artifact_version = str(version_children[0].text)
  # 80.0.1-SNAPSHOT   80.0.1   80    79
  # 80.0.1            80.0.1   80    79
  # 80.1.0-SNAPSHOT   80.1     80    79
  # 80.1.0.0          80.1     80    79
  # 80.1.0.0-SNAPSHOT 80.1     80    79
  # 80.1.0            80.1     80    79
  github_rel_version = re.sub("-SNAPSHOT$", "", artifact_version)
  # Remove trailing `.0`
  github_rel_version = re.sub("[\\.0]+$", "", github_rel_version)
  api_report_version = github_rel_version.split(".", 1)[0]
  api_report_prev_version = str(int(api_report_version) - 1)
  iculog.info("Versions:")
  iculog.info(f"  artifact_version={artifact_version}")
  iculog.info(f"  github_rel_version={github_rel_version}")
  iculog.info(f"  api_report_version={api_report_version}")
  iculog.info(f"  api_report_prev_version={api_report_prev_version}")


# Copy the icu artifacts from the local maven repo to the lib folder,
# so that we can use it as classpath.
def copy_dependency_artifacts():
  iculog.title("Copy dependency artifacts")
  icufs.makecleandir(lib_dir)
  all_dependencies = [
      "core",
      "collate",
      "icu4j-charset",
      "currdata",
      "langdata",
      "regiondata",
      "translit",
      "tools_build",
  ]
  for dependency in all_dependencies:
    icuproc.run_with_logging(
        "mvn dependency:copy"
        + f" -Dartifact=com.ibm.icu:{dependency}:{artifact_version}"
        + f" -DoutputDirectory={lib_dir}",
        logfile=f"copy_dep_{dependency}.log",
    )


def build_icu():
  iculog.title("Build ICU4J")
  icuproc.run_with_logging("mvn clean --batch-mode", logfile="icu4j_clean.log")
  icuproc.run_with_logging(
      "mvn install --batch-mode -DskipITs -DskipTests",
      logfile="icu4j_install.log",
  )


def gather_api():
  iculog.title("Collect API information (GatherAPI)")
  icuproc.run_with_logging(
      "mvn site --batch-mode -DskipITs -DskipTests -P gatherapi",
      logfile="mvn_site_gatherapi.log",
  )
  check_file_created(
      os.path.join(out_dir, f"icu4j{api_report_version}.api3.gz")
  )


def generate_reports():
  iculog.title("Generate various report formats")
  new_api_file = os.path.join(out_dir, f"icu4j{api_report_version}.api3.gz")
  old_api_file = f"tools/build/icu4j{api_report_prev_version}.api3.gz"

  iculog.subtitle("reportTitle apireport :: Run API report generator tool")
  out_file = os.path.join(
      out_dir,
      f"icu4j_compare_{api_report_prev_version}_{api_report_version}.html",
  )
  icuproc.run_with_logging(
      f"java -cp {lib_dir}/*"
      + " com.ibm.icu.dev.tool.docs.ReportAPI"
      + f" -old: {old_api_file} -new: {new_api_file} -html -out: {out_file}",
      logfile="apireport_icu4j_compare_html.log",
  )
  check_file_created(out_file)

  iculog.subtitle(
      "checkDeprecated :: Check consistency between javadoc "
      + "@deprecated and @Deprecated annotation"
  )
  run_results = icuproc.run_with_logging(
      f"java -cp {lib_dir}/*"
      + " com.ibm.icu.dev.tool.docs.DeprecatedAPIChecker"
      + f" {new_api_file}",
      ok_result=[0, 6],
      logfile="apireport_check_deprecated.log",
  )
  iculog.error("\n" + run_results.stdout)

  iculog.subtitle(
      "checkAPIStatusConsistency :: "
      + "Check consistency between API class status "
      + "and methods overriding java.lang.Object"
  )
  # If you need classes excluded from this check,
  # define following property in build-local.properties.
  # e.g. checkAPIStatusConsistency.skip.classes=
  #     com.ibm.icu.text.Normalizer;com.ibm.icu.util.ULocale
  icuproc.run_with_logging(
      f"java -cp {lib_dir}/*"
      + " com.ibm.icu.dev.tool.docs.APIStatusConsistencyChecker"
      + f" {new_api_file} checkAPIStatusConsistency.skip.classes=",
      logfile="apireport_check_consistency.log",
  )

  iculog.subtitle(
      "draftAPIsHTML :: "
      + "Run API collector tool & generate draft API report in html"
  )
  out_file = os.path.join(out_dir, "draftAPIs.html")
  icuproc.run_with_logging(
      f"java -cp {lib_dir}/*"
      + " com.ibm.icu.dev.tool.docs.CollectAPI"
      + f" -f Draft -o {out_file} {new_api_file}",
      logfile="apireport_check_consistency.log",
  )
  check_file_created(out_file)

  iculog.subtitle(
      "draftAPIsTSV :: "
      + "Run API collector tool and generate draft API report in TSV"
  )
  out_file = os.path.join(out_dir, "draftAPIs.tsv")
  icuproc.run_with_logging(
      f"java -cp {lib_dir}/*"
      + " com.ibm.icu.dev.tool.docs.CollectAPI"
      + f" -f Draft -o {out_file} -t {new_api_file}",
      logfile="apireport_check_consistency.log",
  )
  check_file_created(out_file)


def check_file_created(file_name: str):
  iculog.info(f"Checking that {file_name} exists")
  if os.path.isfile(file_name):
    iculog.info(f"Output file {file_name} generated")
  else:
    iculog.failure(f"Error generating output file {file_name}")


def main() -> int:
  init_versions()
  build_icu()
  copy_dependency_artifacts()
  gather_api()
  generate_reports()
  print("DONE")
  return 0


if __name__ == "__main__":
  sys.exit(main())
