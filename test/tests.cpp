#include <gtest/gtest.h>
#include "thirteen.h"

#include <sstream>
#include <stdexcept>

TEST(ThirteenConstructors, DefaultConstructor) {
    Thirteen s;
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.getDigit(0), 0);
    EXPECT_EQ(s.toString(), "0");
}

TEST(ThirteenConstructors, FillConstructorValid) {
    Thirteen s(4, 5);
    EXPECT_EQ(s.getSize(), 4);
    EXPECT_EQ(s.getDigit(0), 5);
    EXPECT_EQ(s.getDigit(1), 5);
    EXPECT_EQ(s.getDigit(2), 5);
    EXPECT_EQ(s.getDigit(3), 5);
    EXPECT_EQ(s.toString(), "5555");
}

TEST(ThirteenConstructors, FillConstructorZeroSize) {
    Thirteen s(0, 5);
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.getDigit(0), 0);
}

TEST(ThirteenConstructors, FillConstructorInvalidDigit) {
    EXPECT_THROW(Thirteen(4, 13), std::invalid_argument);
}

TEST(ThirteenConstructors, StringConstructorSimple) {
    Thirteen s("1A");
    EXPECT_EQ(s.toString(), "1A");
    EXPECT_EQ(s.getSize(), 2);
}

TEST(ThirteenConstructors, StringConstructorSingleDigit) {
    Thirteen s("5");
    EXPECT_EQ(s.toString(), "5");
    EXPECT_EQ(s.getSize(), 1);
}

TEST(ThirteenConstructors, StringConstructorEmpty) {
    Thirteen s("");
    EXPECT_EQ(s.toString(), "0");
    EXPECT_EQ(s.getSize(), 1);
}

TEST(ThirteenConstructors, StringConstructorInvalid) {
    EXPECT_THROW(Thirteen("1G"), std::invalid_argument);
}

TEST(ThirteenConstructors, InitializerListConstructor) {
    Thirteen s({1, 10});
    EXPECT_EQ(s.toString(), "1A");
}

TEST(ThirteenConstructors, InitializerListEmpty) {
    Thirteen s({});
    EXPECT_EQ(s.toString(), "0");
}

TEST(ThirteenConstructors, InitializerListWithLeadingZeros) {
    Thirteen s({0, 0, 5});
    EXPECT_EQ(s.toString(), "5");
}

TEST(ThirteenConstructors, InitializerListInvalidDigit) {
    EXPECT_THROW(Thirteen({1, 13}), std::invalid_argument);
}

TEST(ThirteenConstructors, CopyConstructor) {
    Thirteen original("1A");
    Thirteen copy(original);
    EXPECT_EQ(copy.toString(), "1A");
    EXPECT_EQ(copy.getSize(), original.getSize());
}

TEST(ThirteenConstructors, MoveConstructor) {
    Thirteen original("1A");
    Thirteen moved(std::move(original));
    EXPECT_EQ(moved.toString(), "1A");
    EXPECT_EQ(original.getSize(), 0);
}

TEST(ThirteenArithmetic, AddSimple) {
    Thirteen n1("1A"); 
    Thirteen n2("2");  
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "1C");  
}

TEST(ThirteenArithmetic, AddWithCarry) {
    Thirteen n1("C");  
    Thirteen n2("1");  
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "10");  
}

TEST(ThirteenArithmetic, AddZero) {
    Thirteen n1("1A");
    Thirteen n2("0");
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "1A");
}

TEST(ThirteenArithmetic, AddBothZero) {
    Thirteen n1("0");
    Thirteen n2("0");
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "0");
}

TEST(ThirteenArithmetic, AddDifferentSizes) {
    Thirteen n1("C");  
    Thirteen n2("1A");  
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "29"); 
}

TEST(ThirteenArithmetic, AddMultipleCarries) {
    Thirteen n1("CC"); 
    Thirteen n2("1");  
    Thirteen sum = n1.add(n2);
    EXPECT_EQ(sum.toString(), "100"); 
}



TEST(ThirteenArithmetic, SubSimple) {
    Thirteen n1("1A");  
    Thirteen n2("2");   
    Thirteen diff = n1.sub(n2);
    EXPECT_EQ(diff.toString(), "18"); 
}

TEST(ThirteenArithmetic, SubWithBorrow) {
    Thirteen n1("10"); 
    Thirteen n2("1"); 
    Thirteen diff = n1.sub(n2);
    EXPECT_EQ(diff.toString(), "C"); 
}

TEST(ThirteenArithmetic, SubEqual) {
    Thirteen n1("1A");
    Thirteen n2("1A");
    Thirteen diff = n1.sub(n2);
    EXPECT_EQ(diff.toString(), "0");
}

TEST(ThirteenArithmetic, SubNegative) {
    Thirteen n1("2");
    Thirteen n2("1A");
    EXPECT_THROW(n1.sub(n2), std::invalid_argument);
}

TEST(ThirteenArithmetic, SubZero) {
    Thirteen n1("1A");
    Thirteen n2("0");
    Thirteen diff = n1.sub(n2);
    EXPECT_EQ(diff.toString(), "1A");
}


TEST(ThirteenComparison, EqualSimple) {
    Thirteen n1("1A");
    Thirteen n2("1A");
    EXPECT_TRUE(n1.isEqual(n2));
}

TEST(ThirteenComparison, NotEqualDifferentDigits) {
    Thirteen n1("1A");
    Thirteen n2("1B");
    EXPECT_FALSE(n1.isEqual(n2));
}

TEST(ThirteenComparison, NotEqualDifferentSizes) {
    Thirteen n1("1A");
    Thirteen n2("A");
    EXPECT_FALSE(n1.isEqual(n2));
}

TEST(ThirteenComparison, LessSmaller) {
    Thirteen n1("5");
    Thirteen n2("1A"); 
    EXPECT_TRUE(n1.isLess(n2));
}

TEST(ThirteenComparison, LessEqual) {
    Thirteen n1("1A");
    Thirteen n2("1A");
    EXPECT_FALSE(n1.isLess(n2));
}

TEST(ThirteenComparison, LessGreater) {
    Thirteen n1("1A");
    Thirteen n2("5");
    EXPECT_FALSE(n1.isLess(n2));
}

TEST(ThirteenComparison, LessDifferentSizes) {
    Thirteen n1("5");    
    Thirteen n2("1A");  
    EXPECT_TRUE(n1.isLess(n2));
}

TEST(ThirteenComparison, GreaterSmaller) {
    Thirteen n1("5");
    Thirteen n2("1A");
    EXPECT_FALSE(n1.isGreater(n2));
}

TEST(ThirteenComparison, GreaterEqual) {
    Thirteen n1("1A");
    Thirteen n2("1A");
    EXPECT_FALSE(n1.isGreater(n2));
}

TEST(ThirteenComparison, GreaterLarger) {
    Thirteen n1("1A");
    Thirteen n2("5");
    EXPECT_TRUE(n1.isGreater(n2));
}



TEST(ThirteenAccessors, GetDigitValid) {
    Thirteen s("1A");
    EXPECT_EQ(s.getDigit(0), 10); 
    EXPECT_EQ(s.getDigit(1), 1);  
}

TEST(ThirteenAccessors, GetDigitOutOfRange) {
    Thirteen s("1A");
    EXPECT_THROW(s.getDigit(5), std::out_of_range);
}

TEST(ThirteenAccessors, GetSize) {
    Thirteen s("1ABC");
    EXPECT_EQ(s.getSize(), 4);
}

TEST(ThirteenAccessors, ToStringVariousCases) {
    EXPECT_EQ(Thirteen("0").toString(), "0");
    EXPECT_EQ(Thirteen("9").toString(), "9");
    EXPECT_EQ(Thirteen("A").toString(), "A");
    EXPECT_EQ(Thirteen("C").toString(), "C");
    EXPECT_EQ(Thirteen("ABC").toString(), "ABC");
}

TEST(ThirteenImmutability, AddDoesNotModify) {
    Thirteen n1("1A");
    Thirteen n2("2");
    Thirteen original = n1;
    n1.add(n2);
    EXPECT_TRUE(n1.isEqual(original));
}

TEST(ThirteenImmutability, SubDoesNotModify) {
    Thirteen n1("1A");
    Thirteen n2("2");
    Thirteen original = n1;
    n1.sub(n2);
    EXPECT_TRUE(n1.isEqual(original));
}
