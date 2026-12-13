#pragma once

#include <format>
#include <iostream>
#include <string>
#include <vector>

// TODO: Namespace

std::string formatHeader1(std::string line);

std::string formatHeader2(std::string line);

std::string formatLine(std::string line);

// In case we want to make changes to how all lines are printed to the terminal
void printLine(const std::string &line);

void printTrace(const std::vector<std::string> &traceLines);
