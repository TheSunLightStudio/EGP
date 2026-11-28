#include <exception>
#include <iostream>
#include <stdexcept>
int main() {
  try {
  } catch (std::exception& error) {
    std::cerr << "Exception: " << error.what() << std::endl;
  }
}
