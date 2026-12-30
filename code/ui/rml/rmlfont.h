/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "ui/rml/rmlfontfnt.h"
#include "ui/rml/rmlfontfon.h"
#include "ui/rml/rmlfontsheet.h"

#include <RmlUi/Core/FontEngineInterface.h>
#include <array>
#include <map>
#include <memory>
#include <vector>


class UISheetFaceClass;
class UIRasterFaceClass;
class UIFntFaceClass;


// At this font size, the images of a sheet font are drawn in their original size.
static const int UI_SHEET_FONT_NOMINAL_SIZE = 16;


class UIFontEngineClass : public Rml::FontEngineInterface
{
	public:
		UIFontEngineClass(void);
		virtual ~UIFontEngineClass(void) override;

		bool Load_Sheets(Rml::String const & family, UIImageIndexed const & index, UIImageIndexed const & alpha);
		bool Load_Strikes(Rml::String const & family, std::vector<UIRasterStrike> const & strikes);
		bool Load_Fnt(Rml::String const & family, UIFntFont const & font, int spacing, bool outlined, bool gradient);
		void Set_Reference_Scale(float scale) { Reference = (scale > 0.0f) ? scale : 1.0f; }

		void Set_Use_Strikes(bool use) { UseStrikes = use; }
		void Set_Fallback(Rml::FontEngineInterface * fallback) { Fallback = fallback; }
		bool Has_Family(Rml::String const & family) const;
		void Reserve_Family(Rml::String const & family);
		void Set_Magnification(int factor);
		virtual void Initialize(void) override;
		virtual void Shutdown(void) override;
		virtual bool LoadFontFace(Rml::String const & filename, int faceindex, bool fallbackface, Rml::Style::FontWeight weight) override;
		virtual bool LoadFontFace(Rml::String const & filename, int faceindex, Rml::String const & family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, bool fallbackface) override;
		virtual bool LoadFontFace(Rml::Span<const Rml::byte> data, int faceindex, Rml::String const & family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, bool fallbackface) override;
		virtual Rml::FontFaceHandle GetFontFaceHandle(Rml::String const & family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, int size) override;
		virtual Rml::FontEffectsHandle PrepareFontEffects(Rml::FontFaceHandle handle, Rml::FontEffectList const & effects) override;
		virtual Rml::FontMetrics const & GetFontMetrics(Rml::FontFaceHandle handle) override;
		virtual int GetStringWidth(Rml::FontFaceHandle handle, Rml::StringView string, Rml::TextShapingContext const & shaping, Rml::Character prior) override;
		virtual int GenerateString(Rml::RenderManager & manager, Rml::FontFaceHandle handle, Rml::FontEffectsHandle effects, Rml::StringView string, Rml::Vector2f position, Rml::ColourbPremultiplied color, float opacity, Rml::TextShapingContext const & shaping, Rml::TexturedMeshList & meshes) override;
		virtual int GetVersion(Rml::FontFaceHandle handle) override;
		virtual void ReleaseFontResources(void) override;

	private:
		// A font from two PCX images, such as dlgsys.
		struct SheetFamily
		{
			Rml::String Name;
			UIImageIndexed Index;
			UIImageIndexed Alpha;
			UISheetFontMetrics Metrics;
		};

		// A Windows bitmap font.
		struct RasterFamily
		{
			Rml::String Name;
			std::vector<UIRasterStrike> Strikes;
		};

		// A font from an .FNT file.
		struct FntFamily
		{
			Rml::String Name;
			UIFntFont Font;
			int Advance = 0;	// Space between two characters.
			int LineHeight = 0;
			bool Gradient = false;
			std::vector<UIFntCell> Cells;
			int AtlasWidth = 0;
			int AtlasHeight = 0;
		};

		struct Shadow
		{
			Rml::Vector2f Offset;
			Rml::Colourb Colour;
		};

		struct EffectSet
		{
			std::vector<Shadow> Back;
			std::vector<Shadow> Front;
			std::array<bool, UI_FNT_ROLES> RoleSet {};
			std::array<Rml::Colourb, UI_FNT_ROLES> Roles {};
			std::vector<std::size_t> Fingerprints;
		};

		SheetFamily const * Find_Family(Rml::String const & family) const;
		RasterFamily const * Find_Raster_Family(Rml::String const & family) const;
		UISheetFaceClass * Find_Face(Rml::FontFaceHandle handle) const;
		UIRasterFaceClass * Find_Raster_Face(Rml::FontFaceHandle handle) const;
		FntFamily const * Find_Fnt_Family(Rml::String const & family) const;
		UIFntFaceClass * Find_Fnt_Face(Rml::FontFaceHandle handle) const;
		bool Load_File_Face(Rml::String const & filename, int faceindex, Rml::String const & family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, bool fallbackface);
		int Generate_Fnt(UIFntFaceClass & face, Rml::RenderManager & manager, EffectSet const * set, Rml::StringView string, Rml::Vector2f position, Rml::ColourbPremultiplied color, float opacity, Rml::TexturedMeshList & meshes);

		Rml::FontEngineInterface * Fallback;	// The engine of RmlUi, for all other fonts.
		int Magnification = 1;					// The textures are enlarged by this factor.
		float Reference = 1.0f;					// Pixels per dp.
		bool UseStrikes = true;
		std::vector<std::unique_ptr<SheetFamily>> Families;
		std::vector<std::unique_ptr<UISheetFaceClass>> Faces;
		std::vector<std::unique_ptr<RasterFamily>> RasterFamilies;
		std::vector<std::unique_ptr<UIRasterFaceClass>> RasterFaces;
		std::vector<std::unique_ptr<FntFamily>> FntFamilies;
		std::vector<std::unique_ptr<UIFntFaceClass>> FntFaces;
		std::vector<EffectSet> EffectSets;
		// The fallback engine reads from these until its Shutdown.
		std::vector<std::unique_ptr<std::vector<Rml::byte>>> FontFiles;
		std::map<Rml::String, bool> FileRequests;
		std::vector<Rml::String> Reserved;
};


void UI_Register_Fnt_Effects(void);
