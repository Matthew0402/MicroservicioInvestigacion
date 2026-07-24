#pragma once
#include <functional>
#include <stdexcept>
#include "httplib.h"
#include "HttpHelpers.hpp"

// Envuelve cada handler HTTP en try-catch y mapea excepciones a HTTP status codes
inline void withExceptionHandling(httplib::Response& res,
                                   std::function<void()> handler) {
    try {
        handler();
    } catch (const std::invalid_argument& e) {
        jsonError(res, 400, e.what());
    } catch (const std::runtime_error& e) {
        jsonError(res, 404, e.what());
    } catch (const std::exception& e) {
        jsonError(res, 500, e.what());
    } catch (...) {
        jsonError(res, 500, "Error interno del servidor");
    }
}
