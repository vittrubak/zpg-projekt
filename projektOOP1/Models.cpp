/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Models.h"

#include <cstddef>

#include "sphere.h"
#include "tree.h"
#include "bushes.h"
#include "truLog.h"
#include "earth.h"
#include "moon.h"
#include "sun.h"
#include "clock.h"
#include "rocket.h"
#include "plain.h"
#include "shrek_model.h"
#include "teren_model.h"
#include "Door_model.h"
#include "skybox_model.h"
#include "fiona_model.h"
#include "EB408_model.h"
#include "Whiteboard_model.h"
#include "table_model.h"
#include "OrangeChair_model.h"
const ModelData Models::sphere = { ::sphere, sizeof(::sphere) / sizeof(float) / 6, VertexFormat::PositionNormal };
const ModelData Models::tree = { ::tree,   sizeof(::tree) / sizeof(float) / 6, VertexFormat::PositionNormal };
const ModelData Models::bushes = { ::bushes, sizeof(::bushes) / sizeof(float) / 6, VertexFormat::PositionNormal };
const ModelData Models::login = { ::truLog, sizeof(::truLog) / sizeof(float) / 6, VertexFormat::PositionNormal };
const ModelData Models::earth = { ::earth,  sizeof(::earth) / sizeof(float) / 9, VertexFormat::PositionColorNormal };
const ModelData Models::sun = { ::sun,    sizeof(::sun) / sizeof(float) / 9, VertexFormat::PositionColorNormal };
const ModelData Models::moon = { ::moon,   sizeof(::moon) / sizeof(float) / 9, VertexFormat::PositionColorNormal };
const ModelData Models::clock = { ::clock,  sizeof(::clock) / sizeof(float) / 9, VertexFormat::PositionNormalColor };
const ModelData Models::rocket = { ::rocket, sizeof(::rocket) / sizeof(float) / 9, VertexFormat::PositionNormalColor };
const ModelData Models::plain = { ::plain, sizeof(::plain) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::shrek = { ::shrek, sizeof(::shrek) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::teren = { ::teren, sizeof(::teren) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::door = { ::door, sizeof(::door) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::fiona = { ::fionaVertices, sizeof(::fionaVertices) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::skybox = { ::skybox, sizeof(::skybox) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::eb408 = { ::eb408, sizeof(::eb408) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::whiteboard = { ::whiteboard, sizeof(::whiteboard) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::table = { ::table, sizeof(::table) / sizeof(float) / 8, VertexFormat::PositionNormalUV };
const ModelData Models::orangeChair = { ::orangeChair, sizeof(::orangeChair) / sizeof(float) / 8, VertexFormat::PositionNormalUV };