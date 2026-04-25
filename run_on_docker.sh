#!/bin/bash

sudo docker build . -t ftrace_container

if [ $? -eq 0 ]
then
	clear
	sudo docker run ftrace_container
	echo ""
else
	echo "Error"
fi
