#ifndef SUBRIP_H
#define SUBRIP_H

#include "subtitle.h"

class SubRip : public Subtitle
{
  public:
	bool read(const std::string& filename) override;
	bool write(const std::string& filename) const override;
};

#endif
