#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <iomanip>
#include <float.h>
#include <cassert>

using namespace std::literals;

size_t ReadSIZE_T()
{
    size_t val;
    std::cin >> val;
    return val;
}

class Stimulator final
{
public:
    Stimulator()
        :
        page_nums_(100'001), // Номера пользователей не превосходят 10^5
        user_nums_(1'001), // Номера страниц не превосходят 1000
        users_count_(0)
    {}

    void READ(const size_t page, const size_t user)
    {
        const size_t last_page = page_nums_[user]; // Страница, прочитанная пользователем ранее
        if (last_page != 0) 
        {
            user_nums_[last_page]--; // Уменьшаем кол-во пользователей, прочитавших эту страницу
        }
        else
        {
            users_count_++; // Новый пользователь
        }

        page_nums_[user] = page;
        user_nums_[page]++;
    }

    double CHEER(const size_t user) const
    {
        double result = 0.;
        const size_t user_page = page_nums_.at(user); // Где именно остановился искомый пользователь
        if (users_count_ == 1 && user_page > 0)
        {
            result = 1.;
        }
        else if (user_page > 0) 
        {
            double users_less_count = std::accumulate(user_nums_.begin() + 1, next(user_nums_.begin(), user_page), 0.); // Суммируем всех тех, кто прочитал меньше
            result = users_less_count / (users_count_ - 1);
        }
        return result;
    }

private:
    std::vector<size_t> page_nums_; // Страница прочитанная конкретным пользователем
    std::vector<size_t> user_nums_; // Сколько пользователей на странице
    size_t users_count_; // Пользователи, для которых случилось событие READ хотябы раз
};

void Test1()
{
    Stimulator stimulator;
    assert(stimulator.CHEER(1) < DBL_EPSILON);
    assert(stimulator.CHEER(5'000) < DBL_EPSILON);
    assert(stimulator.CHEER(100'000) < DBL_EPSILON);
}

void Test2()
{
    Stimulator stimulator;
    stimulator.READ(1, 1);
    assert(std::abs(stimulator.CHEER(1) - 1.) < DBL_EPSILON);
    for (size_t i = 2; i <= 1'000; i++)
    {
        stimulator.READ(i, 1);
        assert(std::abs(stimulator.CHEER(1) - 1.) < DBL_EPSILON);
    }  
}

void Test3()
{
    Stimulator stimulator;
    stimulator.READ(4, 1);
    stimulator.READ(5, 2);
    assert(stimulator.CHEER(1) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(2) - 1.) < DBL_EPSILON);
}

void Test4()
{
    Stimulator stimulator;
    for (size_t i = 1; i <= 100'000; i++)
    {
        stimulator.READ(1, i);
        if (i == 1)
        {           
            assert(std::abs(stimulator.CHEER(i) - 1.) < DBL_EPSILON);
        }
        else
        {
            assert(stimulator.CHEER(i) < DBL_EPSILON);
        }
    }
}

void Test5()
{
    Stimulator stimulator;
    stimulator.READ(1, 1);
    stimulator.READ(2, 2);
    stimulator.READ(3, 3);
    stimulator.READ(4, 4);
    stimulator.READ(5, 5);
    stimulator.READ(6, 6);
    assert(stimulator.CHEER(7) < DBL_EPSILON);
    assert(stimulator.CHEER(1) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(2) - (1. / 5.)) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(3) - (2. / 5.)) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(4) - (3. / 5.)) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(5) - (4. / 5.)) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(6) - (5. / 5.)) < DBL_EPSILON);
}

void Test6()
{
    Stimulator stimulator;
    stimulator.READ(1, 1);
    stimulator.READ(2, 2);
    stimulator.READ(1'000, 100'000);
    assert(stimulator.CHEER(3) < DBL_EPSILON);
    assert(std::abs(stimulator.CHEER(100'000) - 1.) < DBL_EPSILON);
}

int main()
{
    Test1();
    Test2();
    Test3();
    Test4();
    Test5();
    Test6();

    Stimulator stimulator;
    int query_count;
    std::cin >> query_count;

    for (int query_id = 0; query_id < query_count; ++query_id)
    {
        std::string query_type;
        std::cin >> query_type;

        if (query_type == "READ"s)
        {
            const size_t user = ReadSIZE_T();
            const size_t page = ReadSIZE_T();
            
            stimulator.READ(page, user);
        }
        else if (query_type == "CHEER"s)
        {
            std::cout << stimulator.CHEER(ReadSIZE_T()) << std::setprecision(6) << std::endl;
        }
    }

    return 0;
}