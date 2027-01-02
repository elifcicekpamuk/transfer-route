set -eu
g++ -std=c++17 -Wall -Wextra -Werror main.cpp -o route
check() {
    expected=$1
    shift
    actual=$(./route "$@" < network.txt)
    test "$actual" = "$expected"
}
check '9 min | Campus -Green-> Park -Green-> Center' Campus Center 4
check '7 min | Campus -Red-> Park -Green-> Center' Campus Center 0
check '18 min | Museum -Blue-> Center -Green-> Park -Green-> Campus' Museum Campus 4
check '0 min | Port' Port Port 2
./route Port Campus 1 < network.txt && exit 1 || test $? = 1
./route Park Unknown 1 < network.txt && exit 1 || test $? = 2
./route Park Center -2 < network.txt && exit 1 || test $? = 2
echo 'A B Green -1' | ./route A B 1 && exit 1 || test $? = 2
./route Campus Museum 4 --svg < network.txt | grep -q 'Transfer +4 min'
echo 'A&B C Green 5' | ./route 'A&B' C 1 --svg | grep -q 'A&amp;B'
./route Park Park 2 --svg < network.txt | grep -q 'Trip · 0 min'
