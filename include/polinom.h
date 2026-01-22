#include "list.h"
#include<string>
#include<algorithm>
class polinom {
	public:
		list p;
		polinom::polinom(std::string& s);

		polinom(list& q);

		polinom();

		polinom polinom::operator +(const polinom& a);

		polinom polinom::operator -(const polinom& a);

		polinom polinom::operator *(const polinom& a);

		polinom polinom::operator *(const double a);

		~polinom();

		friend std::ostream& operator <<(std::ostream& out, const polinom& a);
};