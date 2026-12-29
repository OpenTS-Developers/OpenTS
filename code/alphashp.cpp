/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "alphashp.h"

#include "_alpha.h"
#include "_tactica.h"
#include "crc.h"
#include "globals.h"
#include "object.h"
#include "objtype.h"
#include "savestream.h"
#include "shapeset.h"
#include "sun.h"
#include "tactical.h"
#include "tracker.h"
#include "vector.h"

#include <algorithm>

DynamicVectorClass<AlphaShapeClass *> AlphaShapes;

unsigned char AlphaShapeClass::BrightnessTable[256][256];
static bool BrightnessCalculated = false;


AlphaShapeClass::AlphaShapeClass(ObjectClass * owner, int x, int y) :
	BASECLASS(),
	Owner(owner),
	ImageData(NULL),
	IsToDelete(false)
{
	ShapeSet const * image = (ShapeSet const *)owner->Class_Of()->AlphaImageData;
	ImageData = image;
	DrawRect = Rect(x, y, image->Get_Width(), image->Get_Height());
	AlphaShapes.Add(this);
	ObjectPtrTracker.Add(this);

	if (!BrightnessCalculated) {
		Calculate_Brightness_Table();
	}
}


AlphaShapeClass::AlphaShapeClass(void) :
	BASECLASS(),
	Owner(NULL),
	DrawRect(0, 0, 0, 0),
	ImageData(NULL),
	IsToDelete(false)
{
	AlphaShapes.Add(this);
	ObjectPtrTracker.Add(this);

	if (!BrightnessCalculated) {
		Calculate_Brightness_Table();
	}
}


AlphaShapeClass::~AlphaShapeClass(void)
{
	AlphaShapes.Delete(this);
	ObjectPtrTracker.Delete(this);
}


ClassID AlphaShapeClass::Class_ID(void) const
{
	return(ClassID_AlphaShapeClass);
}


RTTIType AlphaShapeClass::Fetch_RTTI(void) const
{
	return(RTTI_ALPHASHAPE);
}


void AlphaShapeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(DrawRect.X);
	crc(DrawRect.Y);
	crc(DrawRect.Width);
	crc(DrawRect.Height);
}


void AlphaShapeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Owner);
	stream.Serialize(DrawRect);
	stream.Serialize(IsToDelete);
}


void AlphaShapeClass::Detach(AbstractClass const * target, bool all)
{
	if (target == Owner) {
		IsToDelete = true;
	}
}


/// <summary>
/// Deletes the shapes whose objects are gone. Call this before drawing.
/// </summary>
void AlphaShapeClass::Update_All(void)
{
	if (!BrightnessCalculated) {
		Calculate_Brightness_Table();
	}

	for (int i = AlphaShapes.Count() - 1; i >= 0; i--) {
		if (AlphaShapes[i]->IsToDelete) {
			delete AlphaShapes[i];
		}
	}
}


/// <summary>
/// Draws only inside one cell, for cells that are redrawn alone.
/// </summary>
/// <param name="point">Top left of the cell on the screen.</param>
void AlphaShapeClass::Draw_In_Area(Point2D const & point, Rect const & cliprect)
{
	#define __ "\x20"
	#define XX "\xDB"

	static const unsigned char _tilemask[] = {
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __
		__ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __
		__ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __
		__ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __
		XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX
		__ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __
		__ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __
		__ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __
		__ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
		__ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ XX XX XX XX __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __ __
	};

	#undef __
	#undef XX

	for (int i = 0; i < AlphaShapes.Count(); i++) {
		if (!AlphaShapes[i]->IsToDelete) {
			Rect r1 = AlphaShapes[i]->DrawRect;
			r1 -= Point2D(TacticalMap->TacPixelX, TacticalMap->TacPixelY);
			r1 += TacticalRect.Top_Left();

			Rect r2 = Intersect(r1, cliprect);
			Rect r3(point.X, point.Y, ISO_TILE_PIXEL_W, ISO_TILE_PIXEL_H);
			Rect r4 = Intersect(r2, r3);

			if (r4.Is_Valid()) {
				int dx = r4.X - r3.X;
				int dy = r4.Y - r3.Y;

				// ImageData is not saved, so get it from the owner after loading.
				ShapeSet const * shape = AlphaShapes[i]->ImageData;
				if (shape == NULL) {
					AlphaShapes[i]->ImageData = (ShapeSet const *)AlphaShapes[i]->Owner->Class_Of()->AlphaImageData;
					shape = AlphaShapes[i]->ImageData;
					if (shape == NULL) continue;
				}
				Rect shape_rect = shape->Get_Rect(0);

				int top = std::max(r4.Y, shape_rect.Y + r1.Y);
				int src_y = top - shape_rect.Y - r1.Y;
				int bottom = std::min(r4.Y + r4.Height, shape_rect.Y + shape_rect.Height + r1.Y);
				int left = std::max(r4.X, shape_rect.X + r1.X);
				int src_x = left - shape_rect.X - r1.X;
				int right = std::min(r4.X + r4.Width, shape_rect.X + shape_rect.Width + r1.X);

				int shape_skip = shape_rect.Width - right + shape_rect.X + src_x + r1.X;
				int alpha_skip = AlphaBuffer->Get_Buffer_Width() - right + left;
				int mask_skip = ISO_TILE_PIXEL_W - r4.Width;

				const unsigned char * maskptr = &_tilemask[ISO_TILE_PIXEL_W * dy + dx];
				unsigned char * shapedata = (unsigned char *)shape->Get_Data(0);

				unsigned short * alphaptr = AlphaBuffer->Get_Buffer_Offset(Point2D(left, top - TacticalRect.Y));
				unsigned char * shapeptr = (unsigned char *)&shapedata[src_x + src_y * shape_rect.Width];
				// The area could continue at the start of the buffer, so check after every pixel.
				if (&alphaptr[right - left + (bottom - top) * AlphaBuffer->Get_Buffer_Width() + 2] >= AlphaBuffer->Get_Buffer_End()) {
					for (int i = top; i < bottom; i++) {
						for (int j = left; j < right; j++) {
							unsigned char pixel = *shapeptr++;
							if (*maskptr++ != '\x20') {
								*alphaptr = BrightnessTable[pixel][*alphaptr];
							}
							alphaptr++;
							alphaptr = AlphaBuffer->Wrap_Overflow(alphaptr);
						}
						shapeptr += shape_skip;
						maskptr += mask_skip;
						alphaptr += alpha_skip;
						alphaptr = AlphaBuffer->Wrap_Overflow(alphaptr);
					}
				} else {
					for (int i = top; i < bottom; i++) {
						for (int j = left; j < right; j++) {
							unsigned char pixel = *shapeptr++;
							if (*maskptr++ != '\x20') {
								*alphaptr = BrightnessTable[pixel][*alphaptr];
							}
							++alphaptr;
						}
						shapeptr += shape_skip;
						alphaptr += alpha_skip;
						maskptr += mask_skip;
					}
				}
			}
		}
	}
}


void AlphaShapeClass::Draw_All(Rect const & cliprect)
{
	for (int i = 0; i < AlphaShapes.Count(); i++) {
		{
			Rect r1 = AlphaShapes[i]->DrawRect;
			r1 -= Point2D(TacticalMap->TacPixelX, TacticalMap->TacPixelY);
			r1 += TacticalRect.Top_Left();

			Rect clip = cliprect;
			Rect r2 = Intersect(r1, clip);

			if (r2.Is_Valid()) {
				int x1 = r1.X;
				int y1 = r1.Y;

				// ImageData is not saved, so get it from the owner after loading.
				ShapeSet const * shape = AlphaShapes[i]->ImageData;
				if (shape == NULL) {
					AlphaShapes[i]->ImageData = (ShapeSet const *)AlphaShapes[i]->Owner->Class_Of()->AlphaImageData;
					shape = AlphaShapes[i]->ImageData;
					if (shape == NULL) continue;
				}
				Rect shape_rect = shape->Get_Rect(0);

				int top = std::max(r2.Y, shape_rect.Y + y1);
				int src_y = top - shape_rect.Y - y1;
				int bottom = std::min(clip.Y + clip.Height, shape_rect.Y + shape_rect.Height + y1);
				int left = std::max(r2.X, shape_rect.X + x1);
				int src_x = left - shape_rect.X - x1;
				int right = std::min(clip.X + clip.Width, shape_rect.X + shape_rect.Width + x1);

				int shape_skip = shape_rect.Width - right + shape_rect.X + x1 + src_x;
				int alpha_skip = AlphaBuffer->Get_Buffer_Width() - right + left;

				unsigned char * shapedata = (unsigned char *)shape->Get_Data(0);

				unsigned short * alphaptr = AlphaBuffer->Get_Buffer_Offset(Point2D(left - TacticalRect.X, top - TacticalRect.Y));

				unsigned char * shapeptr = (unsigned char *)&shapedata[src_x + src_y * shape_rect.Width];
				// The area could continue at the start of the buffer, so check after every pixel.
				if (&alphaptr[right - left + (bottom - top) * AlphaBuffer->Get_Buffer_Width() + 2] >= AlphaBuffer->Get_Buffer_End()) {
					for (int i = top; i < bottom; i++) {
						for (int j = left; j < right; j++) {
							unsigned char pixel = *shapeptr++;
							*alphaptr = BrightnessTable[pixel][*alphaptr];
							alphaptr++;
							alphaptr = AlphaBuffer->Wrap_Overflow(alphaptr);
						}
						shapeptr += shape_skip;
						alphaptr += alpha_skip;
						alphaptr = AlphaBuffer->Wrap_Overflow(alphaptr);
					}
				} else {
					for (int i = top; i < bottom; i++) {
						for (int j = left; j < right; j++) {
							unsigned char pixel = *shapeptr++;
							*alphaptr = BrightnessTable[pixel][*alphaptr];
							++alphaptr;
						}
						shapeptr += shape_skip;
						alphaptr += alpha_skip;
					}
				}
			}
		}
	}
}


void AlphaShapeClass::Calculate_Brightness_Table(void)
{
	BrightnessCalculated = true;
	for (int i = 0; i < 256*256; i++) {
		int low = i % 256;
		int high = i / 256;
		// 127 leaves the brightness as it is.
		int brightness = std::max(0, std::min(255, low * high / 127));
		// The index runs past the first row, so this fills the whole table.
		BrightnessTable[0][i] = brightness;
	}
}
