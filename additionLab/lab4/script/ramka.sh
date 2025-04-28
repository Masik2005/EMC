ENTER_ACS=$(tput smacs) #переходим в режим псевдографики
EXIT_ACS=$(tput rmacs) #выходим из режима псевдографики

YGOL1="${ENTER_ACS}l${EXIT_ACS}" # ┌
YGOL2="${ENTER_ACS}k${EXIT_ACS}" # ┐
YGOL3="${ENTER_ACS}m${EXIT_ACS}" # └
YGOL4="${ENTER_ACS}j${EXIT_ACS}" # ┘
GORIZONT="${ENTER_ACS}q${EXIT_ACS}" # ─
VERT="${ENTER_ACS}x${EXIT_ACS}" # │

ROW=10
COL=5

tput cup $ROW $COL; echo "$YGOL1$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$YGOL2"
for i in {1..6}; do
    tput cup $((ROW + i)) $COL; echo "$VERT        $VERT"
done
tput cup $((ROW + 7)) $COL; echo "$YGOL3$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$GORIZONT$YGOL4"
