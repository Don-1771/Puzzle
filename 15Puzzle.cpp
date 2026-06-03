#include <iostream>
#include <format>
#include <string_view>
#include <cassert>
#include <random>

constexpr int g_sizeBoard{ 4 };
//=============================================================================
class Direction
{
public:
   enum Type
   {
      comand_Forward = 'w',
      comand_Back = 's',
      comand_Right = 'd',
      comand_Left = 'a',
      comand_Exit = 'q',
      //MaxNumberComand ,
   };

public:
   Direction(Direction::Type typeComand = comand_Forward) 
      : m_comand{typeComand}
   {}

   Direction::Type getComand() const { return m_comand; }
   bool operator!=(const Direction& direction) { return m_comand != direction.m_comand; }
   Direction operator-() const;

   static Direction::Type toD(const char& ch) { return static_cast<Direction::Type>(ch); }
   static Direction getRandomDirection();

   friend std::istream& operator>>(std::istream& in, Direction& direction);
   friend std::ostream& operator<<(std::ostream& out, Direction& direction);

private:
   Type m_comand{};
};
//-----------------------------------------------------------------------------
Direction Direction::operator-() const 
{
   assert(Direction::comand_Exit && "Wrong Direction object");
   switch (m_comand)
   {
   case Direction::comand_Forward: return Direction{comand_Back};      
   case Direction::comand_Back: return Direction{comand_Forward};      
   case Direction::comand_Right: return Direction{comand_Left};     
   case Direction::comand_Left: return Direction{comand_Right};      
   }
   return Direction::comand_Forward;
}
//-----------------------------------------------------------------------------
Direction Direction::getRandomDirection()
{
   std::random_device rd;  
   std::mt19937 gen(rd()); 
   std::uniform_int_distribution<> distrib(1, 4); 

   switch (distrib(gen))
   {
   case 1: return Direction{comand_Forward};
   case 2: return Direction{comand_Back};
   case 3: return Direction{comand_Right};
   case 4: return Direction{comand_Left};
   default:
      return Direction{comand_Forward};
   }
}
//-----------------------------------------------------------------------------
std::istream& operator>>(std::istream& in, Direction& direction)
{
   char input{};
   while (true)
   {
      in >> input;
      if(   input != Direction::comand_Forward 
         && input != Direction::comand_Back
         && input != Direction::comand_Right
         && input != Direction::comand_Left
         && input != Direction::comand_Exit)          
      {
         std::cin.clear();
         std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
         continue;
      }
      direction.m_comand = Direction::toD(input);
      return in;
   }   
}
//-----------------------------------------------------------------------------
std::ostream& operator<<(std::ostream& out, Direction& direction)
{
   switch (direction.m_comand)
   {
   case(Direction::comand_Forward): out << "up"; return out;
   case(Direction::comand_Back): out << "down"; return out;
   case(Direction::comand_Right): out << "right"; return out;
   case(Direction::comand_Left): out << "left"; return out;
   case(Direction::comand_Exit): out << "\n\nBye!\n\n"; return out;
   default: out << "???"; return out;
   }

}
//=============================================================================
namespace UserInput
{
   Direction::Type toDT(char ch)
   {
      return static_cast<Direction::Type>(ch);
      
   }

   Direction Input()
   {
      Direction comand{};
      while (true)
      {
         std::cin >> comand;
         if(!std::cin)
         {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
         }

         std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
         if(comand != Direction::comand_Exit)
            std::cout << "You entered direction: " << comand << '\n';
         return comand;
      }
   }
}
//=============================================================================
class Tile
{
public:
   Tile() = default;
   Tile(int DisplayNumber) : m_DisplayNumber{DisplayNumber} {}

   int getNum() const { return m_DisplayNumber; }
   bool isEmpty() const { return !m_DisplayNumber; }

   friend std::ostream& operator<<(std::ostream& out, const Tile& tile);
private:
   int m_DisplayNumber{};
};
//-----------------------------------------------------------------------------
std::ostream& operator<<(std::ostream& out, const Tile& tile)
{
   if (tile.m_DisplayNumber)
      out << std::format("{:^4}", tile.m_DisplayNumber);
   else
      out << "    ";
   return out;
}
//=============================================================================
struct Point
{
   int X{};
   int Y{};

   //Point(int X = 0, int Y = 0) : m_X{ X }, m_Y{ Y } {};

   Point getAdjacentPoint (const Direction& direction);

   bool operator==(const Point& point) { return (X == point.X) && (Y == point.Y); }
   bool operator!=(const Point& point) { return (X != point.X) || (Y != point.Y); }

   friend std::ostream& operator<<(std::ostream& out, const Point& point);


};
//-----------------------------------------------------------------------------
Point Point::getAdjacentPoint(const Direction& direction)
{
   switch (direction.getComand())
   {
   case Direction::comand_Forward: if(Y != 0) --Y; break;
   case Direction::comand_Back: if(Y != g_sizeBoard - 1) ++Y; break;
   case Direction::comand_Right: if(X != g_sizeBoard - 1) ++X; break;
   case Direction::comand_Left: if(X != 0) --X; break;
   }
   return *this;
}
//-----------------------------------------------------------------------------
std::ostream& operator<<(std::ostream& out, const Point& point)
{
   out << "Point{ " << point.X << ", " << point.Y << "}";
   return out;
}
//=============================================================================
class Board
{
public:
   Board() : arr{} 
   {
      for (int i = 0; i < g_sizeBoard; ++i)
         for (int j = 0; j < g_sizeBoard; ++j)
            arr[i][j] = i*4 + j + 1;
      arr[3][3] = 0;
   }

   void moveTile(const Direction& direction);
   bool checkWin() const;
   friend std::ostream& operator<<(std::ostream& out, const Board& board);

private:
   Tile arr[g_sizeBoard][g_sizeBoard];
   Point m_nullTile{ 3, 3 };
};
//-----------------------------------------------------------------------------
void Board::moveTile(const Direction& direction)
{
   Point testMove{ m_nullTile };
   if (testMove.getAdjacentPoint(-direction) == m_nullTile)
      return;

   arr[m_nullTile.Y][m_nullTile.X] = arr[testMove.Y][testMove.X];
   arr[testMove.Y][testMove.X] = 0;
   m_nullTile = testMove;
}
//-----------------------------------------------------------------------------
bool Board::checkWin() const
{
   Tile arrforWin[g_sizeBoard][g_sizeBoard]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0 };
   for (int i = 0; i < g_sizeBoard; ++i)
      for (int j = 0; j < g_sizeBoard; ++j)
         if (arr[i][j].getNum() != arrforWin[i][j].getNum())
            return false;
   return true;
}
//-----------------------------------------------------------------------------
std::ostream& operator<<(std::ostream& out, const Board& board)
{
   for (std::size_t i = 0; i < g_sizeBoard; ++i)
   {
      for (std::size_t j = 0; j < g_sizeBoard; ++j)
         out << board.arr[i][j];
      out << '\n';
   }
   out << '\n';
   return out;
}
//=============================================================================
int main()
{
   Board board{};

   for(int i = 0; i < 100; ++i)
      board.moveTile(Direction::getRandomDirection());
      std::cout << board;

   Direction comandUser{};
   while (comandUser != Direction::comand_Exit)
   {
      comandUser = UserInput::Input();
      board.moveTile(comandUser);
      std::cout << board;
      if (board.checkWin())
      {
         std::cout << "\n\nYou won!\n\n";
         comandUser = Direction::comand_Exit;
      }
   }

   return 0;
}
//=============================================================================
