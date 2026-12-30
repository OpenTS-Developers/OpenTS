/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "scheme.h"

#include "_surface.h"
#include "detmath.h"
#include "lightcon.h"
#include "sun.h"
#include "vector.h"

#include <cmath>
#include <cstring>

bool _indexes[256] =
{
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	1,	1,	1,	1,	1,	1,	1,	1,	1,	1,
	0,	0,	0,	0,	0,	0,	0,	0,	0,	0,
	0,	0,	0,	0,	0,	1
};

DynamicVectorClass<ColorScheme *> ColorSchemes;


ConvertClass *Build_Light_Converter(HSVClass & hsv, const PaletteClass & base, const PaletteClass & screenpalette, PaletteClass * remapped, Surface const & typicalsurface, int intensity_levels, int r, int g, int b, bool *indexes)
{
	int hue = hsv.Get_Hue();
	int saturation = hsv.Get_Saturation();
	int value = hsv.Get_Value();

	*remapped = base;

	double cos_step = DEG_TO_RAD(14.0 / 3.0);
	double sin_step = DEG_TO_RAD(8.0 / 3.0);

	for (int i = 0; i < 16; i++) {
		double cosval = DEG_TO_RAD(20) + (i * cos_step);
		double sinval = DEG_TO_RAD(50) + (i * sin_step);
		if (i == 0) {
			cosval = DEG_TO_RAD(360.0/32.0); // 11.25 degrees, expressed in radians.
		}

		int sat = int(DetMath::sin(sinval) * saturation);
		int val = int(DetMath::cos(cosval) * value);

		// Colors 16 to 31 are the house color, from bright to dark.
		(*remapped)[i + 16] = HSVClass(hue, sat, val);
	}

	return(new LightConvertClass(*remapped, screenpalette, typicalsurface, r, g, b, false, indexes, intensity_levels));
}


ConvertClass *Build_Converter(HSVClass & hsv, const PaletteClass & base, const PaletteClass & screenpalette, Surface const & typicalsurface, PaletteClass *remapped)
{
	int hue = hsv.Get_Hue();
	int saturation = hsv.Get_Saturation();
	int value = hsv.Get_Value();

	PaletteClass pal = base;

	double cos_step = DEG_TO_RAD(14.0 / 3.0);
	double sin_step = DEG_TO_RAD(8.0 / 3.0);

	for (int i = 0; i < 16; i++) {
		double cosval = DEG_TO_RAD(20) + (i * cos_step);
		double sinval = DEG_TO_RAD(50) + (i * sin_step);
		if (i == 0) {
			cosval = DEG_TO_RAD(360.0/32.0); // 11.25 degrees, expressed in radians.
		}

		int sat = int(DetMath::sin(sinval) * saturation);
		int val = int(DetMath::cos(cosval) * value);

		pal[i + 16] = HSVClass(hue, sat, val);
	}

	if (remapped != NULL) {
		*remapped = pal;
	}

	return(new ConvertClass(pal, screenpalette, typicalsurface));
}


ColorScheme::ColorScheme(void) :
	Name(NULL),
	HSV(0,0,0),
	Converter(NULL),
	IntensityLevels(1)
{
	ColorSchemes.Add(this);
	ID = ColorSchemes.Count();
}


ColorScheme::ColorScheme(const char *name, HSVClass &hsv, const PaletteClass & base, const PaletteClass & screenpalette, int intensity_levels) :
	Name(strdup(name)),
	HSV(hsv),
	Converter(NULL),
	IntensityLevels(intensity_levels),
	Color(16),
	BrightColor(15),
	Shadow(25),
	Background(24),
	Corners(22),
	Highlight(16),
	Box(19),
	Bright(16),
	Underline(16),
	Bar(21)

{
	Converter = (LightConvertClass *)Build_Light_Converter(HSV, base, screenpalette, &Palette, *VisibleSurface, intensity_levels, NORMAL_LIGHT, NORMAL_LIGHT, NORMAL_LIGHT, _indexes);

	ColorSchemes.Add(this);
	ID = ColorSchemes.Count();
}


void ColorScheme::Build_Light_Converters(const PaletteClass & base, const PaletteClass & screenpalette, int r, int g, int b)
{
	if (Converter != NULL) {
		delete Converter;
		Converter = NULL;
	}

	Converter = (LightConvertClass *)Build_Light_Converter(HSV, base, screenpalette, &Palette, *VisibleSurface, IntensityLevels, r, g, b, _indexes);
}


ColorScheme::~ColorScheme(void)
{
	if (Name != NULL) {
		free(Name);
	}
	Name = NULL;

	if (Converter != NULL) {
		delete Converter;
	}
	Converter = NULL;

	ColorSchemes.Delete(this);
}


bool ColorScheme::operator==(ColorScheme const & that)
{
	return(stricmp(Name, that.Name) == 0);
}


bool ColorScheme::operator!=(ColorScheme const & that)
{
	return(stricmp(Name, that.Name) != 0);
}


int ColorScheme::Find_Or_Make(char const * name, HSVClass & hsv, const PaletteClass & base, const PaletteClass & screenpalette, int intensity_levels)
{
	while (true) {
		for (int i = 0; i < ColorSchemes.Count(); i++) {
			if (stricmp(name, ColorSchemes[i]->Name) == 0 && ColorSchemes[i]->IntensityLevels == intensity_levels) {
				return(i);
			}
		}
		new ColorScheme(name, hsv, base, screenpalette, intensity_levels);
	}
}


ColorScheme * Fetch_Scheme_By_Name(char const * name, int intensity_levels)
{
	int id = Fetch_Scheme_Index_By_Name(name, intensity_levels);

	if (id >= 0) {
		return(ColorSchemes[id]);
	}

	return(NULL);
}


int Fetch_Scheme_Index_By_Name(char const * name, int intensity_levels)
{
	for (int i = 0; i < ColorSchemes.Count(); i++) {
		if (stricmp(name, ColorSchemes[i]->Name) == 0 && ColorSchemes[i]->IntensityLevels == intensity_levels) {
			return(i);
		}
	}
	return(-1);
}
