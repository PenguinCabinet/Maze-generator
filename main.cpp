#include <cstdio>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

class random_trun_class
{

public:
    std::vector<double> p;
    void init(std::vector<double> p_data)
    {
        p = p_data;
    }

    int Get()
    {
        double temp = (double)(rand()) / (double)RAND_MAX;
        double temp2 = 0;
        for (int i = 0; i < p.size(); i++)
        {
            if (temp2 <= temp && temp < temp2 + p[i])
                return i;
            temp2 += p[i];
        }
        return -1;
    }
};

void PRINT_data_func(std::vector<std::vector<bool>> &v);

int startx = -1;
int starty = -1;
int ENDx = -1;
int ENDy = -1;

random_trun_class random_trun;

void resize_vec_func(std::vector<std::vector<bool>> &v, int n1, int n2)
{
    v.resize(n1);
    for (int i = 0; i < v.size(); i++)
    {
        v[i].resize(n2);
        for (int i2 = 0; i2 < v[i].size(); i2++)
        {
            v[i][i2] = true;
        }
    }
}

bool random_trun_END(std::vector<std::vector<bool>> &v, int x, int y)
{
    return (y - 2 > 0 &&
            v[y - 2][x]) ||
           (y + 2 < v.size() &&
            v[y + 2][x]) ||
           (x - 2 > 0 &&
            v[y][x - 2]) ||
           (x + 2 < v[0].size() &&
            v[y][x + 2]);
}

void Make_data(std::vector<std::vector<bool>> &v, int x, int y)
{

    ENDx = x;
    ENDy = y;

    while (random_trun_END(v, x, y))
    {
        //  PRINT_data_func(v);
        int temp = random_trun.Get();
        if (temp == 0)
        {
            if ((y - 2 > 0 &&
                 v[y - 2][x]))
            {
                v[y - 1][x] = false;
                v[y - 2][x] = false;
                Make_data(v, x, y - 2);
            }
        }
        if (temp == 1)
        {
            if ((y + 2 < v.size() &&
                 v[y + 2][x]))
            {
                v[y + 1][x] = false;
                v[y + 2][x] = false;
                Make_data(v, x, y + 2);
            }
        }
        if (temp == 2)
        {
            if ((x - 2 > 0 &&
                 v[y][x - 2]))
            {
                v[y][x - 1] = false;
                v[y][x - 2] = false;
                Make_data(v, x - 2, y);
            }
        }
        if (temp == 3)
        {
            if ((x + 2 < v[0].size() &&
                 v[y][x + 2]))
            {
                v[y][x + 1] = false;
                v[y][x + 2] = false;
                Make_data(v, x + 2, y);
            }
        }
    }
}

bool Make_data_END(std::vector<std::vector<bool>> &v)
{

    for (int y = 1; y < int(v.size() / 2 - 1); y += 2)
    {
        for (int x = 1; x < int(v[y].size() / 2 - 1); x += 2)
        {
            if (random_trun_END(v, x, y))
                return true;
        }
    }

    return false;
}

void Make_data(std::vector<std::vector<bool>> &v)
{

    int x = 2 * (rand() % int(v.size() / 2 - 1)) + 1;
    int y = 2 * (rand() % int(v[0].size() / 2 - 1)) + 1;

    startx = x;
    starty = y;

    v[y][x] = false;

    Make_data(v, x, y);
}

void PRINT_data_func(std::vector<std::vector<bool>> &v)
{

    for (int y = 0; y < v.size(); y++)
    {
        for (int x = 0; x < v[y].size(); x++)
        {
            if (startx == x && starty == y)
            {
                std::cout << "*";
            }
            else if (ENDx == x && ENDy == y)
            {
                std::cout << "/";
            }
            else if (v[y][x])
            {
                std::cout << "+";
            }
            else
            {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
}

// 壁 True 無し False
int main(int argc, char **args)
{

    int x, y;
    srand((unsigned)time(NULL));

    std::cout << "Width and height must be odd numbers." << std::endl;

    if (argc < 3)
    {
        std::cout << "height>";
        std::cin >> y;
        std::cout << "width>";
        std::cin >> x;
    }
    else
    {
        x = atoi(args[1]);
        y = atoi(args[2]);
    }

    if (!(x % 2 != 0 && y % 2 != 0))
    {
        std::cout << "width and height are not odd numbers." << std::endl;
        return 0;
    }

    std::vector<std::vector<bool>> data;

    resize_vec_func(data, y, x);

    random_trun.init(std::vector<double>{0.25, 0.25, 0.25, 0.25});

    Make_data(data);

    PRINT_data_func(data);

    return 0;
}
