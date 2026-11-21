#include <exception>
#include <stdexcept>
#include <iostream>
int main() {
  try {} catch (std::exception& error) {
    std::cerr << "Exception: " << error.what() << std::endl;
  }
}
