#include <exception>
#include <iostream>
#include <stdexcept>
#include <EGP/Engine.hpp>
int main() {
  try {
    EGP::Engine engine;
    engine.loop();
  } catch (std::exception& error) {
    std::cerr << "Exception: " << error.what() << std::endl;
  }
}
