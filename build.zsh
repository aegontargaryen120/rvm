#!/bin/zsh
source ~/.zshrc

clang main.c -o rvm -Wall -Wextra -Wpedantic -Werror -Wswitch-enum
if [ $? -eq 0 ]; then
  ./rvm
else
  echo "\n"
fi
