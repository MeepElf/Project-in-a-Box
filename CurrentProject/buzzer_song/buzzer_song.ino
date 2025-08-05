#include <vector>

using namespace std;

const int pin = pinIn;

//frenquency assignment
const double B_2 = 7902.13;
const double A_sh_2 = 7458.62;
const double A_2 = 7040;
const double G_sh_2 = 6644.88;
const double G_2 = 6271.93;
const double F_sh_2 = 5919.91;
const double F_2 = 5587.65;
const double E_2 = 5274.04;
const double D_sh_2 = 4978.03;
const double D_2 = 4698.63;
const double C_sh_2 = 4434.92;
const double C_2 = 4186.01;

const double B = 3951.07;
const double A_sh = 3729.31;
const double A = 3520;
const double G_sh = 3322.44;
const double G = 3135.96;
const double F_sh = 2959.96;
const double F = 2793.83;
const double E = 2637.02;
const double D_sh = 2489.02;
const double D = 2349.32;
const double C_sh = 2217.46;
const double C = 2093;


//quarter note length
const int qn = 250;

struct note 
{
  double freq;
  int duration;
};

vector<note> song =  {
    {440, 500},  // 440 Hz, 500 ms
    {523, 300},  // 523 Hz, 300 ms
    {587, 400}   // 587 Hz, 400 ms
};






void playSong(vector<note> song)
{
  for(i = 0; i < song.size()-1;i = i+2)
  {
    play(pin;song[i].freq,song[i].duration);
  }
}

void play(int p, double note, int note_length){
  tone(p,note);
  delay(qn*note_length);
}

void rest(int rest_length){
  noTone(pin);
  delay(qn*rest_length);
}


void daisy_bell(){
  play(pin, C_2, 3);
  
  play(pin, A, 3);
  
  play(pin, F, 3);

  play(pin, C, 3);

  play(pin, D, 1);
  play(pin, E, 1);
  play(pin, F, 1);

  play(pin, D, 2);
  play(pin, F, 1);
  
  play(pin, C, 3);

  rest(3);
  
  play(pin, D, 3);
  
  play(pin, A_sh, 3);
  
  play(pin, A, 3);

  play(pin, F, 3);
  
  play(pin, D, 1);
  play(pin, E, 1);
  play(pin, F, 1);

  play(pin, G, 2);
  play(pin, A, 1);
  
  play(pin, G, 3);
  
  rest(3);
  play(pin, A, 1);

  play(pin, A_sh, 1);
  play(pin, A, 1);
  play(pin, G, 1);

  play(pin, C_2, 2);
  play(pin, A, 1);

  play(pin, G, 1);
  play(pin, F, 4);
  play(pin, G, 1);

  play(pin, A, 2);
  play(pin, F, 1);

  play(pin, D, 2);
  play(pin, F, 1);

  play(pin, D, 1);
  play(pin, C, 3);

  rest(1);
  play(pin, C, 1);

  play(pin, F, 2);
  play(pin, A, 1);

  play(pin, G, 1);
  rest(2);

  play(pin, F, 2);
  play(pin, A, 1);

  play(pin, G, 1);
  play(pin, A, 1);
  play(pin, A_sh, 1);

  play(pin, C, 1);
  play(pin, A, 1);
  play(pin, F, 1);

  play(pin, G, 2);
  play(pin, C, 1);

  play(pin, F, 3);

  rest(6);
}

