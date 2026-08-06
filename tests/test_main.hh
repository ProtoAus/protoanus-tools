#pragma once

#include <string>
#include <vector>

extern bool tests_verbose;

const std::vector<std::string> &get_current_test_log();

// protoanus-tools ships different DEFAULTS from upstream ericw-tools (see CHANGES.md).
// The test suite is a regression net against UPSTREAM behaviour and is worth keeping that
// way, so every run passes -upstreamdefaults. Push these into the argv vector BEFORE a
// test's own extra args, so a test that deliberately wants a fork default can still ask
// for it explicitly.
//
// The fork's own defaults are covered separately by TEST(forkDefaults, ...), which parse
// without this.
const std::vector<std::string> &upstream_default_args();