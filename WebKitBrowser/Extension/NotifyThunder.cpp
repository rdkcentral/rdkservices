/*
 * If not stated otherwise in this file or this component's LICENSE file the
 * following copyright and licenses apply:
 *
 * Copyright 2020 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "Module.h"
#include "NotifyThunder.h"

namespace Thunder {
namespace JavaScript {
namespace NotifyThunder {

void InjectJS(WebKitScriptWorld* world, WebKitFrame* frame)
{
    if (webkit_frame_is_main_frame(frame) == false)
        return;

    JSCContext* jsContext = webkit_frame_get_js_context_for_script_world(frame, world);

    // wpe.NotifyWPEFramework is part of the runtime API used by web applications,
    // keep it as an alias of wpe.NotifyThunder.
    static const char wpeNotifyThunder[] = "var wpe = {};\n"
        "wpe.NotifyThunder = function() {\n"
        "  let retval = new Array;\n"
        "  for (let i = 0; i < arguments.length; i++) {\n"
        "    retval[i] = arguments[i];\n"
        "  }\n"
        "  window.webkit.messageHandlers.wpeNotifyThunder.postMessage(retval);\n"
        "};\n"
        "wpe.NotifyWPEFramework = wpe.NotifyThunder;";
    JSCValue* result = jsc_context_evaluate(jsContext, wpeNotifyThunder, -1);
    g_object_unref(result);

    g_object_unref(jsContext);
}

}  // NotifyThunder
}  // JavaScript
}  // Thunder
