#ifndef SPURV_CLINE_H
#define SPURV_CLINE_H

#include <glm/vec3.hpp>
#include <vector>


namespace Spurv::Components
{

struct CLine
{
    std::vector<glm::vec3> mPoints;
    glm::vec3 mColor{1.0f, 1.0f, 1.0f};
};

}


#endif //SPURV_CLINE_H
