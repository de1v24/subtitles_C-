#ifndef ASS_H
#define ASS_H

#include "subtitle.h"

class ASS : public Subtitle
{
  public:
	bool read(const std::string& filename) override;
	bool write(const std::string& filename) const override;
};

#endif
