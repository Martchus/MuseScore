/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-Studio-CLA-applies
 *
 * MuseScore Studio
 * Music Composition & Notation
 *
 * Copyright (C) 2021 MuseScore Limited and others
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "notationscenemodule.h"

#include "modularity/ioc.h"
#include "interactive/iinteractiveuriregister.h"

#include "internal/notationsceneconfiguration.h"
#include "internal/midiinputoutputcontroller.h"
#include "internal/qt/qtclipboard.h"
#include "internal/qt/qtplatformuisettings.h"

using namespace mu::notation;
using namespace muse;
using namespace muse::modularity;

static const std::string mname("notationscene");

std::string NotationSceneModule::moduleName() const
{
    return mname;
}

void NotationSceneModule::registerExports()
{
    m_configuration = std::make_shared<NotationSceneConfiguration>();

    globalIoc()->registerExport<INotationSceneConfiguration>(mname, m_configuration);
    globalIoc()->registerExport<IClipboard>(mname, new QtClipboard());
    globalIoc()->registerExport<IPlatformUiSettings>(mname, new QtPlatformUiSettings());
}

void NotationSceneModule::resolveImports()
{
    auto ir = globalIoc()->resolve<muse::interactive::IInteractiveUriRegister>("notationscene");
    if (ir) {
        ir->registerQmlUri(Uri("musescore://notation/parts"), "MuseScore.NotationScene", "PartsDialog");
        ir->registerQmlUri(Uri("musescore://notation/selectmeasurescount"), "MuseScore.NotationScene", "SelectMeasuresCountDialog");
        ir->registerQmlUri(Uri("musescore://notation/editgridsize"), "MuseScore.NotationScene", "EditGridSizeDialog");
        ir->registerQmlUri(Uri("musescore://notation/percussionpanelpadswap"), "MuseScore.NotationScene", "PercussionPanelPadSwapDialog");
        ir->registerQmlUri(Uri("musescore://notation/editpercussionshortcut"), "MuseScore.NotationScene", "EditPercussionShortcutDialog");
    }
}

void NotationSceneModule::onInit(const IApplication::RunMode&)
{
    m_configuration->init();
}

IContextSetup* NotationSceneModule::newContext(const muse::modularity::ContextPtr& ctx) const
{
    return new NotationSceneContext(ctx);
}

void NotationSceneContext::registerExports()
{
    m_midiInputOutputController = std::make_shared<MidiInputOutputController>(iocContext());
}

void NotationSceneContext::onInit(const IApplication::RunMode& mode)
{
    if (mode == IApplication::RunMode::GuiApp) {
        m_midiInputOutputController->init();
    }
}
