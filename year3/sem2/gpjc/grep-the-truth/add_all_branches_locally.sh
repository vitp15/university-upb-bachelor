#!/bin/bash
for b in $(git branch -r | grep -v '\->'); do git branch --track "${b#origin/}" "$b"; done
git fetch origin
