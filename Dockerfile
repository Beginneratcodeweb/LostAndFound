FROM gcc:13
WORKDIR /app
COPY . .
RUN g++ -std=c++17 loast_and_found.cpp -o app -lpthread
EXPOSE 8080
CMD ["./app"]