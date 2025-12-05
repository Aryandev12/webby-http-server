#include"response.h"
std::string HttpResponse::frameHttpResponse(
    const std::string statuscode,
    const std::string statusmsg,
    std::map<std::string, std::string> headers,
    const std::string body,
    const std::string mimetype)
{
    headers["Content-Type"] = mimetype;
    headers["Content-Length"] = std::to_string(body.size());

    std::ostringstream headerStream;
    headerStream << "HTTP/1.1 " << statuscode << " " << statusmsg << "\r\n";

    for (auto &h : headers) {
        headerStream << h.first << ": " << h.second << "\r\n";
    }

    headerStream << "\r\n";  // END OF HEADERS

    std::string header = headerStream.str();

    // 🔥 Return header + raw binary body (NO stream insertion)
    return header + body;
}
