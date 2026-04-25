FROM ubuntu:latest

RUN apt -y update && apt-get -y install make gcc uuid-dev
COPY . .

RUN make re
ENTRYPOINT ["./ftrace", "toto.out"]


