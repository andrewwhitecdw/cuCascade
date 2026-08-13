"""
Regression test for the docstring class-name mismatch in
reservation_manager_configurator.hpp.

Verifies that the Doxygen @class tag and the embedded usage example match the
actual C++ class name, and that the stale/incorrect name no longer appears.
"""

import pathlib
import re

import pytest


def test_docstring_class_name_matches_actual_class():
    repo_root = pathlib.Path(__file__).resolve().parents[2]
    header = (
        repo_root
        / "include"
        / "cucascade"
        / "memory"
        / "reservation_manager_configurator.hpp"
    )
    assert header.exists(), f"Header not found: {header}"

    text = header.read_text(encoding="utf-8")

    # The actual C++ class declaration must exist.
    assert re.search(r"class\s+reservation_manager_configurator\s*{", text), (
        "Actual class declaration for reservation_manager_configurator is missing"
    )

    # The docstring must not reference the stale/incorrect name anywhere.
    assert "reservation_manager_config_builder" not in text, (
        "Stale docstring class name reservation_manager_config_builder still present"
