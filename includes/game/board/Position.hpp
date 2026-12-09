#pragma once

class Position{

    private:

        long long int x = 0;
        long long int y = 0;

    public:

        Position(){}

        Position(long long int x, long long int y) : x(x), y(y){}

        long long int get_x() const{

            return x;

        }

        long long int get_y() const{

            return y;

        }

        bool operator==(const Position& another) const{

            return (x == another.x) && (y == another.y);

        }

        bool operator!=(const Position& another) const{

            return !(*this == another);

        }

        Position operator+(const Position& another) const{

            return Position(x + another.get_x(), y + another.get_y());

        }

        Position operator-(const Position& another) const{

            return Position(x - another.get_x(), y - another.get_y());

        }

        Position operator*(long long int scalar) const{

            return Position(x * scalar, y * scalar);

        }

};