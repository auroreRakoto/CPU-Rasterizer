/**
 * TP 5ETI IMI- CPE Lyon - 2015-2016
 */

#include "lib/common/error_handling.hpp"
#include "discrete/bresenham.hpp"
#include "discrete/line_discrete.hpp"
#include "discrete/line_interpolation_parameter.hpp"
#include "image/image.hpp"
#include "image/drawer.hpp"
#include "discrete/triangle_scanline.hpp"
#include "image/image_zbuffer.hpp"
#include "lib/mesh/mesh.hpp"
#include "lib/mesh/mesh_io.hpp"
#include "render_engine/render_engine.hpp"
#include "lib/3d/mat4.hpp"
#include "lib/3d/mat3.hpp"
#include "image/texture.hpp"
#include "lib/common/basic_functions.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

using namespace cpe;

int main(int argc, char *argv[])
{
    std::cout << "***********************" << std::endl;
    std::cout << "run " << argv[0] << " with " << argc - 1 << " parameters ... \n" << std::endl;

    std::string mesh_path = "data/dino.obj";
    std::string texture_path = "data/dino.ppm";

    if (argc > 1)
        mesh_path = argv[1];

    if (argc > 2)
        texture_path = argv[2];

    try
    {
        int const Nx = 400;
        int const Ny = 250;

        image im(Nx, Ny);
        im.fill({1.0f, 1.0f, 1.0f});

        im(20, 10) = color(1.0f, 1.0f, 0.0f);
        im(21, 10) = color(1.0f, 0.0f, 0.0f);

        for (int k = 0; k < 20; ++k)
            im(10 + k, 5) = color(k / 20.0f, 0.0f, 1.0f - k / 20.0f);

        for (int i = 0; i < 20; ++i)
        {
            float scale = i / 20.0f;
            im(5, 2 + i) = color(scale, scale, scale);
        }

        line_discrete line;
        line.push_back(ivec2(4, 5));
        line.push_back({5, 6});
        ivec2 const p(6, 7);
        line.push_back(p);

        for (ivec2 const& p : line)
            im(p) = color(1.0f, 0.0f, 1.0f);

        image_zbuffer zbuf(im.size());
        draw_triangle(im, zbuf, {15, 12}, {2, 17}, {6, 3}, {0, 0, 1}, {0, 1, 0}, {1, 0, 0}, -10.10f, -10.5f, -10.3f);

        mat4 model;
        mat4 view;
        mat4 projection;
        projection.set_projection_perspective(60 * M_PI / 180.0f, 1.0f, 0.1f, 20.0f);

        // Input assets are bundled in the image and resolved from /workspace/projet.
        mesh m = load_mesh_file(mesh_path);

        cpe::texture t;
        t.load(texture_path);

        m.transform_apply_rotation({0.5, 1, 0}, -M_PI / 4.0f);
        m.transform_apply_translation({0, 0, -1.5f});
        m.fill_color({1, 0, 1});
        m.fill_normal();

        render(im, zbuf, m, model, view, projection, t);

        // Keep generated artifacts in the host-mounted renders directory.
        im.save("../renders/mon_image.ppm");
    }
    catch (cpe::exception_cpe const& e)
    {
        std::cout << "**********************************" << std::endl;
        std::cout << "**********************************" << std::endl;
        std::cout << "Exception found" << std::endl;
        std::cout << e.info() << std::endl;
        std::cout << "\nSaving backtrace in file backtrace_log.txt" << std::endl;
        std::cout << "**********************************" << std::endl;
        std::cout << "**********************************" << std::endl;

        std::ofstream back_file("backtrace_log.txt");
        back_file << e.info() << std::endl;
        back_file << e.info_backtrace();
        back_file.close();

        exit(1);
    }

    std::cout << "Exit Main" << std::endl;
    return 0;
}
