#ifndef PROCSIM_HPP
#define PROCSIM_HPP

#include <cstdint>
#include <cstdio>
#include <list>
#include <vector>

#define DEFAULT_K0 1
#define DEFAULT_K1 2
#define DEFAULT_K2 3
#define DEFAULT_R 8
#define DEFAULT_F 4

using namespace std;

typedef struct _Instruction {
  uint32_t instruction_address;
  int32_t FU;
  int32_t src_reg[2];
  int32_t dest_reg;
  bool in_use;
  bool completed;
  int32_t instr_num;
} Instruction;

class Sim {
private:
  int cycle_num;
  int instr_num;
  int max_disp;
  int sum_disp;
  int rav;
  int k0av;
  int k1av;
  int k2av;
  int f;

public:
  // getters
  Sim(int r, int k0, int k1, int k2, int f);
  int get_cycle_num();
  int get_instr_num();
  int get_max_disp();
  int get_sum_disp();
  int get_rav();
  int get_k0av();
  int get_k1av();
  int get_k2av();

  // setters
  void set_cycle_num(int value);
  void set_instr_num(int value);
  void set_max_disp(int value);
  void set_sum_disp(int value);
  void set_rav(int value);
  void set_k0av(int value);
  void set_k1av(int value);
  void set_k2av(int value);

  // Increment functions
  void inc_cycle_num();
  void inc_instr_num();
  void inc_max_disp();
  void inc_sum_disp();
  void inc_rav();
  void inc_k0av();
  void inc_k1av();
  void inc_k2av();

  // Decrement functions
  void dec_cycle_num();
  void dec_instr_num();
  void dec_max_disp();
  void dec_sum_disp();
  void dec_rav();
  void dec_k0av();
  void dec_k1av();
  void dec_k2av();

  //Instruction processing
  bool read_instruction(Instruction *inst);
  void read_instructions();


  // Stage functions
  void fetch();
  int fetch_l; int fetch_r;
  void dispatch();
  void schedule();

  list<Instruction> d_queue;
  list<Instruction> rs;
  int rs_cap;
  list<Instruction *> executing;
  vector<Instruction> fetch_store;
};

typedef struct _proc_stats_t {
  float avg_inst_retired;
  float avg_inst_fired;
  float avg_disp_size;
  unsigned long max_disp_size;
  unsigned long retired_instruction;
  unsigned long cycle_count;
} proc_stats_t;

void setup_proc(uint64_t r, uint64_t k0, uint64_t k1, uint64_t k2, uint64_t f);
void run_proc(proc_stats_t *p_stats, Sim *sim);
void complete_proc(proc_stats_t *p_stats);

#endif /* PROCSIM_HPP */
