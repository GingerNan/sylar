#include "sylar/http/http.h"
#include "sylar/log.h"

void test_request()
{
    auto req = std::make_shared<sylar::http::HttpRequest>();
    req->setHeader("host", "www.baidu.com");
    req->setBody("hello sylar");

    req->dump(std::cout) << std::endl;
}

void test_response()
{
    auto rsp = std::make_shared<sylar::http::HttpResponse>();
    rsp->setHeader("X-X", "sylar");
    rsp->setBody("hello sylar");
    rsp->setStatus((sylar::http::HttpStatus)400);
    rsp->setClose(false);

    rsp->dump(std::cout) << std::endl;
}

int main(int argc, char** argv)
{
    // test_request();
    test_response();
    return 0;
}