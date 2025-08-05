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

boolean songOn;
void onSwitch(boolean o){
  songOn = o;
}

//quarter note length
const int qn = 250;

void play(int p, double note, int note_length){
  if(songOn){
    tone(p,note);
    delay(qn*note_length);
  }
  else{
    noTone(p);
    delay(1);
  }
}

void rest(int p, int rest_length){
  noTone(p);
  if(songOn){
    delay(qn*rest_length);
  }
  else{
    delay(1);
  }
}


void daisy_bell(int p){
  songOn = true;
  
  play(p, C_2, 3);
  
  play(p, A, 3);
  
  play(p, F, 3);

  play(p, C, 3);

  play(p, D, 1);
  play(p, E, 1);
  play(p, F, 1);

  play(p, D, 2);
  play(p, F, 1);
  
  play(p, C, 3);

  rest(p,3);
  
  play(p, D, 3);
  
  play(p, A_sh, 3);
  
  play(p, A, 3);

  play(p, F, 3);
  
  play(p, D, 1);
  play(p, E, 1);
  play(p, F, 1);

  play(p, G, 2);
  play(p, A, 1);
  
  play(p, G, 3);
  
  rest(p,3);
  play(p, A, 1);

  play(p, A_sh, 1);
  play(p, A, 1);
  play(p, G, 1);

  play(p, C_2, 2);
  play(p, A, 1);

  play(p, G, 1);
  play(p, F, 4);
  play(p, G, 1);

  play(p, A, 2);
  play(p, F, 1);

  play(p, D, 2);
  play(p, F, 1);

  play(p, D, 1);
  play(p, C, 3);

  rest(p,1);
  play(p, C, 1);

  play(p, F, 2);
  play(p, A, 1);

  play(p, G, 1);
  rest(p, 2);

  play(p, F, 2);
  play(p, A, 1);

  play(p, G, 1);
  play(p, A, 1);
  play(p, A_sh, 1);

  play(p, C, 1);
  play(p, A, 1);
  play(p, F, 1);

  play(p, G, 2);
  play(p, C, 1);

  play(p, F, 3);

  rest(p,6);
}
