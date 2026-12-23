// The laser classes reach these methods through their vtables. Taking each
// address keeps the standard convention and the stack realignment of a virtual
// method while the classes themselves are still modelled as separate views.
#include "CurvedLaserArea.hpp"
#include "CurvedLaserInitialize.hpp"
#include "CurvedLaserPhoto.hpp"
#include "CurvedLaserProgram.hpp"
#include "CurvedLaserTransition.hpp"
#include "CurvedLaserUpdate.hpp"
#include "InfiniteLaserArea.hpp"
#include "InfiniteLaserInitialize.hpp"
#include "InfiniteLaserPhoto.hpp"
#include "InfiniteLaserProgram.hpp"
#include "InfiniteLaserTransition.hpp"
#include "InfiniteLaserUpdate.hpp"
#include "LaserAcceleration.hpp"
#include "LineLaserArea.hpp"
#include "LineLaserInitialize.hpp"
#include "LineLaserPhoto.hpp"
#include "LineLaserProgram.hpp"
#include "LineLaserTransition.hpp"
#include "LineLaserUpdate.hpp"
#include "StraightLaserContact.hpp"
#include "StraightLaserDraw.hpp"

#define LASER_SLOT(name, method) \
    __declspec(naked) void name() { __asm { mov eax, offset method } }

LASER_SLOT(LaserSlot00, CurvedLaserAreaView::ApplyArea)
LASER_SLOT(LaserSlot01, CurvedLaserInitializationView::Initialize)
LASER_SLOT(LaserSlot02, CurvedLaserPhotoView::ScorePhoto)
LASER_SLOT(LaserSlot03, CurvedLaserProgramView::AdvanceProgram)
LASER_SLOT(LaserSlot04, CurvedLaserTransitionView::Transition)
LASER_SLOT(LaserSlot05, CurvedLaserUpdateView::Update)
LASER_SLOT(LaserSlot06, InfiniteLaserAreaView::ApplyArea)
LASER_SLOT(LaserSlot07, InfiniteLaserAreaView::ClearRectangle)
LASER_SLOT(LaserSlot08, InfiniteLaserInitializationView::Initialize)
LASER_SLOT(LaserSlot09, InfiniteLaserPhotoView::ScorePhoto)
LASER_SLOT(LaserSlot10, InfiniteLaserProgramView::AdvanceProgram)
LASER_SLOT(LaserSlot11, InfiniteLaserTransitionView::Transition)
LASER_SLOT(LaserSlot12, InfiniteLaserUpdateView::Update)
LASER_SLOT(LaserSlot13, LineLaserAccelerationView::Accelerate)
LASER_SLOT(LaserSlot14, CurvedLaserAccelerationView::Accelerate)
LASER_SLOT(LaserSlot15, LineLaserAreaView::ApplyArea)
LASER_SLOT(LaserSlot16, LineLaserAreaView::ClearRectangle)
LASER_SLOT(LaserSlot17, LineLaserInitializationView::Initialize)
LASER_SLOT(LaserSlot18, LineLaserPhotoView::ScorePhoto)
LASER_SLOT(LaserSlot19, LineLaserProgramView::AdvanceProgram)
LASER_SLOT(LaserSlot20, LineLaserTransitionView::Transition)
LASER_SLOT(LaserSlot21, LineLaserUpdateView::Update)
LASER_SLOT(LaserSlot22, LineLaserContactView::Contact)
LASER_SLOT(LaserSlot23, InfiniteLaserContactView::Contact)
LASER_SLOT(LaserSlot24, LineLaserDrawView::Draw)
LASER_SLOT(LaserSlot25, InfiniteLaserDrawView::Draw)
