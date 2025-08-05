

// convert a character to an index in codeMapping array
// YOU CAN USE THIS FUNCTION TO CONVERT FROM A CHARACTER TO 
// AN INDEX IN THE CODEMAPPING ARRAY
#define EMPTY_INDEX 0
#define FULL_INDEX  1
int charToIndex(char c){
  // 0-9 are indices 2-11 in codeMapping
  if ('0' <= c && c <= '9')
    return 2 + (c - '0');
   
  // a-z are indices 12-27 in codeMapping
  if ('a' <= c && c <= 'z')
    return 12 + (c - 'a');

  // capital letters get turned into lower case ones
  if ('A' <= c && c <= 'Z')
    return 12 + (c - 'A');

  // if character is not alphanumeric, return blanks
  return EMPTY_INDEX;
}

// populates a length 4 hex array to feed into 7 segment
// substring starting from index ind of String s
// if ind is out of bounds, construct substring with spaces
void displayString(String s, int ind, bool colon){
  uint8_t val[4];
  for (int i=0; i<4; i++, ind++){
    if (ind < 0 || ind >= s.length())
      val[i] = codeMapping[EMPTY_INDEX];
    else val[i] = codeMapping[charToIndex(s[ind])];
  }

  // light up the middle colon if colon is true!
  if (colon) val[1] |= 0x80;
  
  display.setSegments(val);
}


// call this function in a loop to display scrolling text
// s: string to display on the 7 seg
// startInd: index on the string (starting from 0) to start
//           scrolling text on the first digit of the 7 segment. 
//           passed to displayString so indices out of bounds 
//           are processed as blanks
// endInd: index on the string to end the text scroll
// startTime: the time that the animation started with millis()
// msPerFrame: number of ms that each frame takes in the animation
void scrollingText(String s, ull startTime, ull msPerFrame){

  // 3 spaces at the start so the first frame has the first character
  // on the rightmost side
  s = "   " + s;
  
  // 1 space at the end so the last frame ends on a blank screen
  s = s + " ";

  // number of frames to display is basically length of the string s
  int numFrames = s.length();
  
  // t is number of milliseconds since startTime
  ull now = millis(), t = now - startTime;
  
  // we use t to calculate the index to start displaying text from the string
  int ind = (t / msPerFrame) % numFrames;

  displayString(s, ind, false);
}
