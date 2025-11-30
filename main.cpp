#include "predictors.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Instruction {
  unsigned long long pc;
  bool taken;
};

std::vector<Instruction> load_trace(const std::string &filename) {
  std::vector<Instruction> trace;
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error opening file: " << filename << std::endl;
    return trace;
  }

  unsigned long long pc;
  std::string outcome;
  while (file >> std::hex >> pc >> outcome) {
    trace.push_back({pc, outcome == "T"});
  }
  return trace;
}

void run_simulation(BranchPredictor *predictor,
                    const std::vector<Instruction> &trace) {
  int correct = 0;
  for (const auto &instr : trace) {
    bool pred = predictor->predict(instr.pc);
    if (pred == instr.taken) {
      correct++;
    }
    predictor->update(instr.pc, instr.taken);
  }

  double accuracy = 100.0 * correct / trace.size();
  std::cout << std::left << std::setw(25) << predictor->name() << ": "
            << std::fixed << std::setprecision(2) << accuracy << "% Accuracy"
            << std::endl;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <trace_file>" << std::endl;
    return 1;
  }

  std::vector<Instruction> trace = load_trace(argv[1]);
  std::cout << "Loaded " << trace.size() << " instructions." << std::endl;
  std::cout << "------------------------------------------------" << std::endl;

  std::vector<BranchPredictor *> predictors;
  predictors.push_back(new AlwaysTaken());
  predictors.push_back(new OneBitPredictor(14)); // 16K entries
  predictors.push_back(new TwoBitPredictor(14));
  predictors.push_back(new GsharePredictor(14));

  for (auto p : predictors) {
    run_simulation(p, trace);
    delete p;
  }

  return 0;
}
