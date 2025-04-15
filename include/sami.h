#ifndef SAMI_H
#define SAMI_H

#include "subtitle.h"

class SAMI : public Subtitle
{
  public:
	bool read(const std::string& filename) override;
	bool write(const std::string& filename) const override;
};

#endif
