#include <gtest/gtest.h>
#include "autoupdater.h"
TEST(Updates, Channels) {
    EXPECT_EQ(AutoUpdater::channel("ID=ubuntu\nVERSION_CODENAME=resolute"),"resolute");
    EXPECT_EQ(AutoUpdater::channel("ID=\"ubuntu\"\nVERSION_CODENAME=stonking"),"stonking");
    EXPECT_TRUE(AutoUpdater::channel("ID=debian\nVERSION_CODENAME=trixie").isEmpty());
    EXPECT_TRUE(AutoUpdater::channel("ID=linuxmint\nUBUNTU_CODENAME=resolute").isEmpty());
}
TEST(Updates, Revision) {
    EXPECT_EQ(AutoUpdater::compare("1.15.0-1","1.15.0-10"),1);
    EXPECT_EQ(AutoUpdater::compare("1.15.0-1","1.15.0-1"),0);
    EXPECT_EQ(AutoUpdater::compare("1.15.0-10","1.16.0-1"),1);
    EXPECT_EQ(AutoUpdater::compare("1.15.0-1","1.14.0-9"),-1);
    EXPECT_EQ(AutoUpdater::compare("1.15.0-1","invalid"),-2);
}
