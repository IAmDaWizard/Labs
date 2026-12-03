#include "../src/Collector.cpp"

#include <gtest/gtest.h>

#include "../src/Capacitor.cpp"
#include "../src/Inductor.cpp"
#include "../src/Resistor.cpp"

TEST(Electronics, Metrics) {
    Base::set_frequency(50);
    Resistor r(100, 5);
    Capacitor c(0.0001, true);
    Inductor l(0.5, false);

    EXPECT_DOUBLE_EQ(r.metric(), 100);
    EXPECT_NEAR(c.metric(), 31.8309886, 1e-6);
    EXPECT_NEAR(l.metric(), 157.0796327, 1e-6);
}

TEST(Electronics, SpecificMethods) {
    Resistor r(100, 5);
    Capacitor c(0.0001, true);
    Inductor l(0.5, false);

    EXPECT_DOUBLE_EQ(r.tolerance(), 5);
    EXPECT_TRUE(c.isElectrolytic());
    EXPECT_FALSE(l.isAirCore());
}

TEST(Electronics, DynamicCast) {
    Resistor r(100, 5);
    Base* ptr = &r;

    EXPECT_NE(dynamic_cast<Resistor*>(ptr), nullptr);
    EXPECT_EQ(dynamic_cast<Capacitor*>(ptr), nullptr);
    EXPECT_EQ(dynamic_cast<Inductor*>(ptr), nullptr);
}

TEST(Electronics, CollectorSum) {
    Base::set_frequency(50);
    Collector collector;
    collector.add(new Resistor(100, 5));
    collector.add(new Capacitor(0.0001, true));
    collector.add(new Inductor(0.5, false));

    EXPECT_EQ(collector.len(), 3);
    EXPECT_NEAR(collector.sum_metrics(), 288.9106213, 1e-6);
}

TEST(Electronics, StreamOutput) {
    Resistor r(100, 5);
    Capacitor c(0.0001, true);
    Inductor l(0.5, false);
    std::ostringstream os;

    os << r << c << l;

    EXPECT_NE(os.str().find("Resistor: R=100 tol=5%"), std::string::npos);
    EXPECT_NE(os.str().find("Capacitor: C=0.0001"), std::string::npos);
    EXPECT_NE(os.str().find("polar=1"), std::string::npos);
    EXPECT_NE(os.str().find("Inductor: L=0.5"), std::string::npos);
    EXPECT_NE(os.str().find("air_core=0"), std::string::npos);
}

TEST(Electronics, StreamInput) {
    Base::set_frequency(50);
    Resistor r;
    Capacitor c;
    Inductor l;
    std::istringstream is("200 10 0.0001 1 0.5 0");

    is >> r >> c >> l;

    EXPECT_FALSE(is.fail());
    EXPECT_DOUBLE_EQ(r.metric(), 200);
    EXPECT_DOUBLE_EQ(r.tolerance(), 10);
    EXPECT_NEAR(c.metric(), 31.8309886, 1e-6);
    EXPECT_NEAR(l.metric(), 157.0796327, 1e-6);
}

TEST(Electronics, EqualityAndConversion) {
    Resistor a(100, 5);
    Resistor b(100, 10);
    Resistor c(200, 5);
    Resistor d(100.0000001, 5);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a == d);
    EXPECT_DOUBLE_EQ(static_cast<double>(a), 100);
}

TEST(Electronics, BoundaryCases) {
    Base::set_frequency(50);
    Resistor r(-100, -5);
    Resistor zero(0, 0);
    Capacitor c(0, true);
    Inductor l(-1, false);
    Collector collector;

    EXPECT_DOUBLE_EQ(r.metric(), 0);
    EXPECT_DOUBLE_EQ(r.tolerance(), 0);
    EXPECT_DOUBLE_EQ(zero.metric(), 0);
    EXPECT_NEAR(c.metric(), 3183.0988618, 1e-6);
    EXPECT_NEAR(l.metric(), 0.314159265, 1e-6);
    EXPECT_EQ(collector.len(), 0);
    EXPECT_DOUBLE_EQ(collector.sum_metrics(), 0);
    EXPECT_THROW(collector[0], std::out_of_range);
}

TEST(Electronics, Clone) {
    Resistor r(100, 5);
    auto copy = r.clone();

    ASSERT_NE(copy.get(), nullptr);
    EXPECT_NE(copy.get(), &r);
    EXPECT_TRUE(*copy == r);
    EXPECT_NE(dynamic_cast<Resistor*>(copy.get()), nullptr);
}

TEST(Electronics, MemoryManagement) {
    Base* r = new Resistor(100, 5);
    Base* c = new Capacitor(0.0001, true);
    Base* l = new Inductor(0.5, false);

    delete r;
    delete c;
    delete l;

    Collector collector;
    collector.add(new Resistor(100, 5));
    collector.add(new Resistor(200, 5));

    collector.remove(&collector[0]);

    ASSERT_EQ(collector.len(), 1);
    EXPECT_DOUBLE_EQ(collector[0].metric(), 200);
}
