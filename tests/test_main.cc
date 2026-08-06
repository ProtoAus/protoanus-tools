#include "test_main.hh"

#include <gtest/gtest.h>

#include <common/log.hh>
#include <common/threads.hh>
#include <common/fs.hh>
#include <common/imglib.hh>

bool tests_verbose = false;

std::vector<std::string> current_test_log_messages;

const std::vector<std::string> &get_current_test_log()
{
    return current_test_log_messages;
}

const std::vector<std::string> &upstream_default_args()
{
    // One switch, not a list of -noX tokens. Individual tokens parse as source::COMMANDLINE,
    // which outranks source::MAP -- so pinning "-bounce 0" here would also override a test
    // map's own "_bounce" worldspawn key, which is exactly how ltfaceQ1.bouncecolorscale and
    // ltfaceQ1.bouncecolorscaleLightgrids broke. -upstreamdefaults instead SKIPS the fork's
    // default blocks, leaving each setting at its upstream value and source::DEFAULT, so map
    // keys apply normally.
    static const std::vector<std::string> args{"-upstreamdefaults"};
    return args;
}

class clear_shared_data_listener : public testing::TestEventListener
{
public:
    void OnTestProgramStart(const testing::UnitTest &unit_test) override { }
    void OnTestIterationStart(const testing::UnitTest &unit_test, int iteration) override { }
    void OnEnvironmentsSetUpStart(const testing::UnitTest &unit_test) override { }
    void OnEnvironmentsSetUpEnd(const testing::UnitTest &unit_test) override { }
    void OnTestSuiteStart(const testing::TestSuite &test_suite) override { }
    void OnTestStart(const testing::TestInfo &test_info) override
    {
        fs::clear();
        img::clear();
        current_test_log_messages.clear();
    }
    void OnTestDisabled(const testing::TestInfo &test_info) override { }
    void OnTestPartResult(const testing::TestPartResult &test_part_result) override { }
    void OnTestEnd(const testing::TestInfo &test_info) override { }
    void OnTestSuiteEnd(const testing::TestSuite &test_suite) override { }
    void OnEnvironmentsTearDownStart(const testing::UnitTest &unit_test) override { }
    void OnEnvironmentsTearDownEnd(const testing::UnitTest &unit_test) override { }
    void OnTestIterationEnd(const testing::UnitTest &unit_test, int iteration) override { }
    void OnTestProgramEnd(const testing::UnitTest &unit_test) override { }
};

void log_print_callback(logging::flag logflag, const char *str)
{
    current_test_log_messages.push_back(str);
}

int main(int argc, char **argv)
{
    logging::preinitialize();

    // writing console colors within test case output breaks doctest/CLion integration
    logging::enable_color_codes = false;
    logging::break_on_error = false;

    logging::set_print_callback(log_print_callback);

    for (int i = 1; i < argc; ++i) {
        // parse "-threads 1"
        if (!strcmp("-threads", argv[i]) || !strcmp("--threads", argv[i])) {
            if (!(i + 1 < argc)) {
                logging::print("--threads requires an argument\n");
                exit(1);
            }
            configureTBB(atoi(argv[i + 1]), false);
            continue;
        }
        // parse "-verbose"
        if (!strcmp("-verbose", argv[i]) || !strcmp("--verbose", argv[i]) || !strcmp("-v", argv[i])) {
            tests_verbose = true;
            continue;
        }
    }

    testing::InitGoogleTest(&argc, argv);

    // clear fs, etc., between each test
    testing::TestEventListeners &listeners = testing::UnitTest::GetInstance()->listeners();
    listeners.Append(new clear_shared_data_listener());

    return RUN_ALL_TESTS();
}
