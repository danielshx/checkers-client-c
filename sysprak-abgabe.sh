#!/bin/bash
# VERSION: 1.3.1

## Config
GAME_TYPE_URL=checkers
GAME_TYPE_NAME=Checkers

function finish() {
    echo
    echo "###########################"
    echo "#  $CHECKS / 7  Checks passed   #"
    echo "###########################"
}

function usage() {
    echo "USAGE: $(basename "$0") [REPOSITORY] [BUILD_DIR] [OPTIONS]" >&2
    echo "OPTIONS:" >&2
    echo -e "\t --spectate \t Open default browser to spectate the game" >&2
    exit
}

function cleanupClient() {
    if ps -p $1 &>/dev/null ; then
        pkill -P $1
        kill $1
    fi
}


CHECKS=0

TIMEOUT=300

PLAYER1=1
PLAYER2=2
EXECNAME=sysprak-client
SPECTATE=false

if [[ $# -lt 2 ]] || [[ $# -gt 3 ]]; then
    usage
fi

trap finish EXIT

REPOSITORY=$1
BUILD_DIR=$2

if [[ $3 == "--spectate" ]]; then
    SPECTATE=true
fi

## clone repository to build dir
if [ -e "$BUILD_DIR" ]; then
    echo "$BUILD_DIR already exists" >&2
    exit 1
fi

## Test 0: Clone and checkout abgabe
git clone $REPOSITORY $BUILD_DIR || exit 1
cd $BUILD_DIR
if [[ -z $(git ls-remote --heads origin abgabe) ]]; then
    echo "Warning: no abgabe-branch in $REPOSITORY" >&2
else
    git checkout origin/abgabe
    ((CHECKS++));
fi

## Test 1: Check size maximum of 500 KiB
if [ $(du -bs --exclude .git | cut -f1) -lt 512000 ]; then
    echo "Filesize: OK"
    ((CHECKS++));
else
    echo "Filesize too big!"
fi

## Test 2: makeflags
MAKEFLAGS=$(make -n)
if [[ $MAKEFLAGS == *"-Wall"* ]] \
&& [[ $MAKEFLAGS == *"-Wextra"* ]]; then
#&& [[ $MAKEFLAGS == *"-Werror"* ]] \
    echo "Makeflags: OK"
    ((CHECKS++));
else
    echo "Makeflags do not contain -Wall and -Wextra!"
fi

## Test 3: Check if the project compiles without errors or warnings
if make -s; then
    echo "Compilation: OK"
    ((CHECKS++));
else
    echo "Compilation did not complete without errors!"
    exit
fi

## create a new game
function createMatch {
    ID=$(curl http://sysprak.priv.lab.nm.ifi.lmu.de/api/v1/matches \
    -H "Content-Type: application/json" \
    -X POST \
    -d '{"type":"'$GAME_TYPE_NAME'","gameGeneric":{"name":"","timeout":3000},"gameSpecific":{},"players":[{"name":"White Player","type":"COMPUTER"},{"name":"Black Player","type":"COMPUTER"}]}' 2>/dev/null | grep -Eow '([a-z0-9]{13})')

    if [[ $ID != "" ]]; then
        echo "Generated new game with ID \"$ID\"." >&2
    else
        echo "Error creating new Game-ID. Exiting..." >&2
        exit
    fi

    echo $ID
}

## prevent malloced memory to be zero-initialized on some systems
export GLIBC_TUNABLES=glibc.malloc.perturb=34

VALGRIND_LOG1=val_p1.log
VALGRIND_LOG2=val_p2.log

## start match 1
ID1=$(createMatch)
./$EXECNAME -g $ID1 -p $PLAYER1 &>/dev/null &
P1PID=$!
./$EXECNAME -g $ID1 -p $PLAYER2 &>/dev/null &
P2PID=$!
$SPECTATE && xdg-open http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID1 &>/dev/null &
$SPECTATE || echo http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID1
if ! (timeout $TIMEOUT tail --pid=$P1PID -f /dev/null && timeout $TIMEOUT tail --pid=$P2PID -f /dev/null) ; then
    echo "Warning: Match 1 aborted" >&2
    cleanupClient $P1PID
    cleanupClient $P2PID
fi

## start match 2, valgrind on player 1
ID2=$(createMatch)
valgrind --log-file=$VALGRIND_LOG1 -q --leak-check=full --trace-children=yes ./$EXECNAME -g $ID2 -p $PLAYER1 &>/dev/null &
P1PID=$!
./$EXECNAME -g $ID2 -p $PLAYER2 &>/dev/null &
P2PID=$!
$SPECTATE && xdg-open http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID2 &>/dev/null &
$SPECTATE || echo http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID2
if ! (timeout $TIMEOUT tail --pid=$P1PID -f /dev/null && timeout $TIMEOUT tail --pid=$P2PID -f /dev/null) ; then
    echo "Warning: Match 2 aborted" >&2
    cleanupClient $P1PID
    cleanupClient $P2PID
fi

## start match 3, valgrind on player 2
ID3=$(createMatch)
./$EXECNAME -g $ID3 -p $PLAYER1 &>/dev/null &
P1PID=$!
valgrind --log-file=$VALGRIND_LOG2 -q --leak-check=full --trace-children=yes ./$EXECNAME -g $ID3 -p $PLAYER2 &>/dev/null &
P2PID=$!
$SPECTATE && xdg-open http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID3 &>/dev/null &
$SPECTATE || echo http://sysprak.priv.lab.nm.ifi.lmu.de/$GAME_TYPE_URL/\#$ID3
if ! (timeout $TIMEOUT tail --pid=$P1PID -f /dev/null && timeout $TIMEOUT tail --pid=$P2PID -f /dev/null) ; then
    echo "Warning: Match 3 aborted" >&2
    cleanupClient $P1PID
    cleanupClient $P2PID
fi

## Test 4: check for successful finishes
while true; do
    read -p "Did the matches finish successfully? [y/n] " yn
    case $yn in
        [Yy]* ) ((CHECKS++)); break;;
        [Nn]* ) break;;
        * ) echo "Please answer yes or no.";;
    esac
done

## Test 5: check valgrind errors
if [[ $(cat $VALGRIND_LOG1 $VALGRIND_LOG2) == "" ]]; then
    echo "Valgrind: OK"
    ((CHECKS++))
else
    echo "Valgrind did find errors:"
    echo "Log for Player 1:"
    cat $VALGRIND_LOG1
    echo -e "\nLog for Player 2:"
    cat $VALGRIND_LOG2
fi

## Test 6: check if config is correctly read
function writeConfig {
    echo "Hostname = localhost"
    echo "PortNumber = 46231"
    echo "GameKindName = Checkers"
}

DUMMYID=0v111q3vt89oq

writeConfig >abgabe.conf
exec 3< <(echo -e "+ MNM Gameserver v3.1 accepting connections\n+ Abgabetest" | nc -l 0.0.0.0 46231 | head -n 1)
./$EXECNAME -c abgabe.conf -g $DUMMYID -p $PLAYER1 &>/dev/null &
CNFCHECKPID=$!

sleep 3
cleanupClient $CNFCHECKPID

# cleanup of tcp socket
echo | nc localhost 46231 &>/dev/null

CLIENTTCPOUT=$(timeout 1 cat <&3)
if [[ $CLIENTTCPOUT != VERSION* ]]; then
    echo "Warning: Custom config file is not working" >&2
    echo "You might be disqualified from the tournament." >&2
else
    ((CHECKS++))
fi

