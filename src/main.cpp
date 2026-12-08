#include <array>
#include <cstdio>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<std::string> execLines(const char *cmd) {
  std::array<char, 256> buffer;
  std::vector<std::string> lines;
  std::string currentLine;

  std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
  if (!pipe) {
    throw std::runtime_error("popen() failed!");
  }

  while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
    currentLine += buffer.data();

    if (!currentLine.empty() && currentLine.back() == '\n') {
      size_t end = currentLine.find_last_not_of(" \t\r\n");

      if (end != std::string::npos) {
        lines.push_back(currentLine.substr(0, end + 1));
      } else {
        lines.push_back("");
      }

      currentLine.clear();
    }
  }

  if (!currentLine.empty()) {
    size_t end = currentLine.find_last_not_of(" \t\r\n");
    lines.push_back(end != std::string::npos ? currentLine.substr(0, end + 1)
                                             : "");
  }

  return lines;
}

int main() {
  std::vector<std::string> diffLines;

  try {
    diffLines = execLines("git diff");
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  std::erase_if(diffLines, [](const std::string &line) {
    return line.rfind("+++ b/", 0) != 0 && line.rfind("--- a/", 0) != 0;
  });
  for (std::string &line : diffLines) {
    line.erase(0, 5);
  }

  for (size_t i = 0; i < diffLines.size(); ++i) {
    std::cout << diffLines[i] << " ";
  }

  std::cout << std::endl;

  return 0;
}
