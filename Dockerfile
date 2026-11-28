FROM ubuntu:22.04
RUN apt-get update && apt-get install -y g++
WORKDIR /app
COPY . .
RUN g++ -O2 cloud_server.cpp -o server
CMD ["./server"]
