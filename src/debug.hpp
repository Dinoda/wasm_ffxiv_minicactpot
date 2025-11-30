#define DEBUGGING
#ifdef DEBUGGING

#include <iostream>
#define DEBUG(x) std::cout << __FILE__ << ":" << __LINE__ << "\t" << x << std::endl;

#else 

#define DEBUG(x) 

#endif
