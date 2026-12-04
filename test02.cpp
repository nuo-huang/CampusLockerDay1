#include <iostream>
int main ()
{
    const int cellCount = 3;

    //用三个bool类型的值表示格口的占用情况，true表示占用，false表示未占用
    bool occupiedCells[cellCount]{true,false,false};

    int selectId = -1;

    for (int index = 0; index < cellCount; ++index)
    {
        //读取格口占用情况
        if (!occupiedCells[index])
        {
            selectId = index + 1;
            break;
        }
    }

    //循环结束以后selectId的值仍为-1，则为无空柜子
    if (selectId == -1)
    {
        std::cout << "Full" << '\n';
    }else
            {
                std::cout << "Cell" << '\n';
            }

    return 0;
}
