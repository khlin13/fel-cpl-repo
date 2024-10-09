#!/bin/bash

# Test script for main.c with public data

echo "The testing begins!"
echo -------------------------
echo "Data 00/Input:"
cat public/pub00.in
echo "Data 00/Output:"
cat public/pub00.in | ./main
echo -------------------------
echo "Data 01/Input:"
cat public/pub01.in
echo "Data 01/Output:"
cat public/pub01.in | ./main
echo -------------------------
echo "Data 02/Input:"
cat public/pub02.in
echo "Data 02/Output:"
cat public/pub02.in | ./main
echo -------------------------
echo "Data 03/Input:"
cat public/pub03.in
echo "Data 03/Output:"
cat public/pub03.in | ./main
echo -------------------------
echo "Data 04/Input:"
cat public/pub04.in
echo "Data 04/Output:"
cat public/pub04.in | ./main
echo -------------------------
echo "Data 05/Input:"
cat public/pub05.in
echo "Data 05/Output:"
cat public/pub05.in | ./main
echo -------------------------
echo "Data 06/Input:"
cat public/pub06.in
echo "Data 06/Output:"
cat public/pub06.in | ./main
echo -------------------------
echo "Data 07/Input:"
cat public/pub07.in
echo "Data 07/Output:"
cat public/pub07.in | ./main
echo -------------------------
echo "Data 08/Input:"
cat public/pub08.in
echo "Data 08/Output:"
cat public/pub08.in | ./main
echo -------------------------
echo "Data 09/Input:"
cat public/pub09.in
echo "Data 09/Output:"
cat public/pub09.in | ./main
echo -------------------------
