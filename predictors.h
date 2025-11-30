#ifndef PREDICTORS_H
#define PREDICTORS_H

#include <cmath>
#include <iostream>
#include <vector>

class BranchPredictor {
public:
  virtual bool predict(unsigned long long pc) = 0;
  virtual void update(unsigned long long pc, bool taken) = 0;
  virtual std::string name() = 0;
  virtual ~BranchPredictor() {}
};

class AlwaysTaken : public BranchPredictor {
public:
  bool predict(unsigned long long pc) override { return true; }
  void update(unsigned long long pc, bool taken) override {}
  std::string name() override { return "Always Taken"; }
};

class OneBitPredictor : public BranchPredictor {
  std::vector<bool> table;
  int mask;

public:
  OneBitPredictor(int bits) {
    table.resize(1 << bits, true); // Init to Taken
    mask = (1 << bits) - 1;
  }
  bool predict(unsigned long long pc) override { return table[pc & mask]; }
  void update(unsigned long long pc, bool taken) override {
    table[pc & mask] = taken;
  }
  std::string name() override { return "1-Bit Predictor"; }
};

class TwoBitPredictor : public BranchPredictor {
  std::vector<int> table; // 00: SN, 01: WN, 10: WT, 11: ST
  int mask;

public:
  TwoBitPredictor(int bits) {
    table.resize(1 << bits, 3); // Init to Strongly Taken
    mask = (1 << bits) - 1;
  }
  bool predict(unsigned long long pc) override { return table[pc & mask] >= 2; }
  void update(unsigned long long pc, bool taken) override {
    int &state = table[pc & mask];
    if (taken) {
      if (state < 3)
        state++;
    } else {
      if (state > 0)
        state--;
    }
  }
  std::string name() override { return "2-Bit Saturating Counter"; }
};

class GsharePredictor : public BranchPredictor {
  std::vector<int> table;
  int global_history;
  int mask;
  int history_mask;

public:
  GsharePredictor(int bits) {
    table.resize(1 << bits, 3);
    mask = (1 << bits) - 1;
    history_mask = mask;
    global_history = 0;
  }
  bool predict(unsigned long long pc) override {
    int index = (pc ^ global_history) & mask;
    return table[index] >= 2;
  }
  void update(unsigned long long pc, bool taken) override {
    int index = (pc ^ global_history) & mask;
    int &state = table[index];
    if (taken) {
      if (state < 3)
        state++;
    } else {
      if (state > 0)
        state--;
    }
    // Update history
    global_history = ((global_history << 1) | (taken ? 1 : 0)) & history_mask;
  }
  std::string name() override { return "Gshare Predictor"; }
};

#endif
