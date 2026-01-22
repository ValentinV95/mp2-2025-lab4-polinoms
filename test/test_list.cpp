#include <gtest.h>
#include <list.h>

TEST(list, can_create_list)
{
	ASSERT_NO_THROW(list());
}

TEST(list, can_delete_list)
{
	list a;
	ASSERT_NO_THROW(a.~list());
}

TEST(list, can_copy_list)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	ASSERT_NO_THROW(list(a));
}

TEST(list, correct_size_of_copy_list)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	list c(a);
	ASSERT_EQ(c.CheckSize(), 1);
}

TEST(list, correct_check_size)
{
	list a;
	const node b(2, 3.4, 0);
	const node c(3, 3.4, 0);
	a.push(b);
	a.push(c);
	ASSERT_EQ(list(a).CheckSize(), 2);
}

TEST(list, can_check_size_1)
{
	list a;
	const node b(2, 3.4, 0);
	const node c(3, 3.4, 0);
	a.push(b);
	a.push(c);
	ASSERT_EQ(list(a).CheckSize(), 2);
}

TEST(list, can_push)
{
	list a;
	const node b(2, 3.4, 0);
	ASSERT_NO_THROW(a.push(b));
}

TEST(list, can_pop)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	ASSERT_NO_THROW(a.pop(b));
}

TEST(list, can_push_new_element)
{
	list a;
	const node b(11, 3.4, 0);
	const node c(2, 3.3, 0);
	a.push(b);
	ASSERT_NO_THROW(a.push(c));
}

TEST(list, can_push_new_element_1)
{
	list a;
	const node b(1, 3.2, 0);
	const node c(2, 3.5, 0);
	a.push(b);
	ASSERT_NO_THROW(a.push(c));
}

TEST(list, correct_push_new_element)
{
	list a;
	const node b(11, 3.4, 0);
	const node c(2, 3.3, 0);
	a.push(b);
	a.push(c);
	ASSERT_EQ(a.CheckSize(), 2);
}

TEST(list, correct_push_not_new_element)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	a.push(b);
	ASSERT_EQ(a.CheckSize(), 1);
}

TEST(list, correct_push_not_new_element_1)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	a.push(b);
	ASSERT_EQ(a.CheckSize(), 1);
}

TEST(list, correct_check_empty)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	ASSERT_EQ(a.is_empty(), 0);
}

TEST(list, correct_check_empty_1)
{
	list a;
	ASSERT_EQ(a.is_empty(), 1);
}

TEST(list, can_delete_list_1)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	ASSERT_NO_THROW(a.~list());
}

TEST(list, can_print_list)
{
	list a;
	const node b(2, 3.4, 0);
	a.push(b);
	std::stringstream q;
	ASSERT_NO_THROW(q << a;);
}