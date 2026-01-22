#include <gtest.h>
#include <polinom.h>

TEST(polinom, can_create_polinom)
{
	ASSERT_NO_THROW(polinom());
}

TEST(polinom, can_create_polinom_by_list)
{
	list a;
	a.push(node(2, 3.4, 0));
	ASSERT_NO_THROW(polinom(a));
}

TEST(polinom, correct_create_polinom_by_list)
{
	list a;
	a.push(node(2, 3.4, 0));
	polinom b(a);
	ASSERT_EQ(b.p.CheckSize(), a.CheckSize());
}

TEST(polinom, can_delete_polinom)
{
	polinom a;
	ASSERT_NO_THROW(a.~polinom());
}
TEST(polinom, can_delete_polinom_1)
{
	list a;
	a.push(node(2, 3.4, 0));
	polinom b(a);
	ASSERT_NO_THROW(b.~polinom());
}

TEST(polinom, correct_add_polinom_1)
{
	std::string a("x");
	polinom p(a);
	std::string b("x");
	polinom q(b);
	std::string c("2x");
	std::stringstream s;
	s << (p+q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_add_polinom_3)
{
	std::string a("x");
	polinom p(a);
	std::string b("-y");
	polinom q(b);
	std::string c("-y+x");
	std::stringstream s;
	s << (p+q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_add_polinom_4)
{
	std::string a("x");
	polinom p(a);
	std::string b("5x");
	polinom q(b);
	std::string c("6x");
	std::stringstream s;
	s << (p + q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_add_polinom_5)
{
	std::string a("x^2+3");
	polinom p(a);
	std::string b("-x^2");
	polinom q(b);
	std::string c("3");
	std::stringstream s;
	s << (p + q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_add_polinom_6)
{
	std::string a("x^2+y^2");
	polinom p(a);
	std::string b("x^2y^2");
	polinom q(b);
	std::string c("y^2+x^2+x^2y^2");
	std::stringstream s;
	s << (p + q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_add_polinom_7)
{
	std::string a("xyz3");
	polinom p(a);
	std::string b("1-xyz3");
	polinom q(b);
	std::string c("1");
	std::stringstream s;
	s << (p + q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_1)
{
	std::string a("x");
	polinom p(a);
	std::string b("-x");
	polinom q(b);
	std::string c("2x");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_3)
{
	std::string a("x");
	polinom p(a);
	std::string b("y");
	polinom q(b);
	std::string c("-y+x");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_4)
{
	std::string a("x");
	polinom p(a);
	std::string b("-5x");
	polinom q(b);
	std::string c("6x");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_5)
{
	std::string a("x^2+3");
	polinom p(a);
	std::string b("x^2");
	polinom q(b);
	std::string c("3");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_6)
{
	std::string a("x^2+y^2");
	polinom p(a);
	std::string b("-x^2y^2");
	polinom q(b);
	std::string c("y^2+x^2+x^2y^2");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_subtract_polinom_7)
{
	std::string a("xyz3");
	polinom p(a);
	std::string b("-1+xyz3");
	polinom q(b);
	std::string c("1");
	std::stringstream s;
	s << (p - q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinom_and_number_1)
{
	std::string a("x");
	polinom p(a);
	std::string c("0");
	std::stringstream s;
	s << (p * 0);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinom_and_number_2)
{
	std::string a("x");
	polinom p(a);
	std::string c("3x");
	std::stringstream s;
	s << (p * 3);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinom_and_number_3)
{
	std::string a("x");
	polinom p(a);
	std::string c("1.23x");
	std::stringstream s;
	s << (p *1.23);
	ASSERT_EQ(s.str(), c);
}


TEST(polinom, correct_multiply_polinoms_1)
{
	std::string a("x");
	polinom p(a);
	std::string b("x");
	polinom q(b);
	std::string c("x^2");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinoms_2)
{
	std::string a("x");
	polinom p(a);
	std::string b("-y");
	polinom q(b);
	std::string c("-xy");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinoms_3)
{
	std::string a("xyz3");
	polinom p(a);
	std::string b("-1+xyz3");
	polinom q(b);
	std::string c("-xyz^3+x^2y^2z^6");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}
TEST(polinom, correct_multiply_polinoms_4)
{
	std::string a("x-y");
	polinom p(a);
	std::string b("x^2+xy+y^2");
	polinom q(b);
	std::string c("-y^3+x^3");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinoms_5)
{
	std::string a("4");
	polinom p(a);
	std::string b("-3.4");
	polinom q(b);
	std::string c("-13.6");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, correct_multiply_polinoms_6)
{
	std::string a("x+y");
	polinom p(a);
	std::string b("-x + y");
	polinom q(b);
	std::string c("y^2-x^2");
	std::stringstream s;
	s << (p * q);
	ASSERT_EQ(s.str(), c);
}

TEST(polinom, throw_when_multiply_polinoms_degree_x_more_9)
{
	std::string a("xy");
	polinom p(a);
	std::string b("x^9");
	polinom q(b);
	ASSERT_THROW(p*q, std::invalid_argument);
}

TEST(polinom, throw_when_multiply_polinoms_degree_y_more_9)
{
	std::string a("xyz");
	polinom p(a);
	std::string b("y^9");
	polinom q(b);
	ASSERT_THROW(p * q, std::invalid_argument);
}

TEST(polinom, throw_when_multiply_polinoms_degree_z_more_9)
{
	std::string a("xyz");
	polinom p(a);
	std::string b("z^9");
	polinom q(b);
	ASSERT_THROW(p * q, std::invalid_argument);
}

TEST(polinom, can_print_polinom)
{
	std::string a("x+y");
	polinom p(a);
	std::stringstream s;
	ASSERT_NO_THROW(s << p);
}

TEST(polinom, correct_create_polinom_by_string)
{
	std::string a("x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_1)
{
	std::string a("y+x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_2)
{
	std::string a("35x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_3)
{
	std::string a("0.123x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_4)
{
	std::string a("-0.12x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_5)
{
	std::string a("y+x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_6)
{
	std::string a("-0.2y+x");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_7)
{
	std::string a("x^3y^2");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_8)
{
	std::string a("x^2y^3z");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, correct_create_polinom_by_string_9)
{
	std::string a("-4.123");
	polinom q(a);
	std::stringstream s;
	s << q;
	ASSERT_EQ(s.str(), a);
}

TEST(polinom, throw_when_create_polinoms_degree_x_more_9)
{
	std::string a("x10yz");
	ASSERT_THROW(polinom p(a), std::invalid_argument);
}

TEST(polinom, throw_when_create_polinoms_degree_y_more_9)
{
	std::string a("xy10z");
	ASSERT_THROW(polinom p(a), std::invalid_argument);
}

TEST(polinom, throw_when_create_polinoms_degree_z_more_9)
{
	std::string a("xyz10");
	ASSERT_THROW(polinom p(a), std::invalid_argument);
}