#undef UFBXWT_TEST_GROUP
#define UFBXWT_TEST_GROUP "nurbs"

UFBXWT_SCENE_TEST(nurbs_curve_simple)
#if UFBXWT_IMPL
{
	ufbxw_node node = ufbxwt_create_node(scene, "Curve");
	ufbxw_nurbs_curve curve = ufbxw_create_nurbs_curve(scene, node);

	ufbxw_vec4 points[] = {
		{ -1.0f, 0.0f, 0.0f, 1.0f },
		{ 0.0f, 1.0f, 0.0f, 1.0f },
		{ 1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxw_real knots[] = { 0, 0, 0, 1, 1, 1 };

	ufbxw_nurbs_curve_set_basis(scene, curve, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_curve_set_control_points(scene, curve, ufbxw_view_vec4_array(scene, points, ufbxwt_arraycount(points)));
}
#endif

UFBXWT_SCENE_CHECK(nurbs_curve_simple)
#if UFBXWT_IMPL
{
	ufbx_node *node = ufbx_find_node(scene, "Curve");
	ufbxwt_assert(node);

	ufbx_nurbs_curve *curve = ufbx_as_nurbs_curve(node->attrib);
	ufbxwt_assert(curve);
	ufbxwt_assert(curve->basis.valid);
	ufbxwt_assert(curve->basis.order == 3);
	ufbxwt_assert(!curve->basis.is_2d);
	ufbxwt_assert(curve->basis.topology == UFBX_NURBS_TOPOLOGY_OPEN);

	ufbx_real knots[] = { 0, 0, 0, 1, 1, 1 };
	ufbxwt_assert(curve->basis.knot_vector.count == ufbxwt_arraycount(knots));
	for (size_t i = 0; i < ufbxwt_arraycount(knots); i++) {
		ufbxwt_assert(curve->basis.knot_vector.data[i] == knots[i]);
	}

	ufbx_vec4 points[] = {
		{ -1.0f, 0.0f, 0.0f, 1.0f },
		{ 0.0f, 1.0f, 0.0f, 1.0f },
		{ 1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxwt_assert(curve->control_points.count == ufbxwt_arraycount(points));
	for (size_t i = 0; i < ufbxwt_arraycount(points); i++) {
		ufbxwt_assert_close_uvec4(err, curve->control_points.data[i], points[i]);
	}
}
#endif

UFBXWT_SCENE_TEST(nurbs_surface_simple)
#if UFBXWT_IMPL
{
	ufbxw_node node = ufbxwt_create_node(scene, "Surface");
	ufbxw_nurbs_surface surface = ufbxw_create_nurbs_surface(scene, node);
	ufbxw_material material = ufbxw_create_material(scene, UFBXW_MATERIAL_FBX_LAMBERT);

	ufbxw_vec4 points[] = {
		{ -1.0f, 0.0f, -1.0f, 1.0f },
		{ 0.0f, -1.0f, -1.0f, 1.0f },
		{ +1.0f, 0.0f, -1.0f, 1.0f },
		{ -1.0f, 1.0f, 0.0f, 1.0f },
		{ 0.0f, 2.0f, 0.0f, 1.0f },
		{ +1.0f, 1.0f, 0.0f, 1.0f },
		{ -1.0f, 0.0f, 1.0f, 1.0f },
		{ 0.0f, -1.0f, 1.0f, 1.0f },
		{ +1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxw_real knots[] = { 0, 0, 0, 1, 1, 1 };

	ufbxw_node_set_material(scene, node, 0, material);

	ufbxw_nurbs_surface_set_basis_u(scene, surface, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_surface_set_basis_v(scene, surface, UFBXW_NURBS_TOPOLOGY_OPEN, 3, ufbxw_view_real_array(scene, knots, ufbxwt_arraycount(knots)));
	ufbxw_nurbs_surface_set_control_points(scene, surface, 3, 3, ufbxw_view_vec4_array(scene, points, ufbxwt_arraycount(points)));
	ufbxw_nurbs_surface_set_single_material(scene, surface, 0);
}
#endif

UFBXWT_SCENE_CHECK(nurbs_surface_simple)
#if UFBXWT_IMPL
{
	ufbx_node *node = ufbx_find_node(scene, "Surface");
	ufbxwt_assert(node);

	ufbx_nurbs_surface *surface = ufbx_as_nurbs_surface(node->attrib);
	ufbxwt_assert(surface);

	ufbx_real knots[] = { 0, 0, 0, 1, 1, 1 };
	for (size_t i = 0; i < 2; i++) {
		const ufbx_nurbs_basis *basis = i == 0 ? &surface->basis_u : &surface->basis_v;
		ufbxwt_assert(basis->valid);
		ufbxwt_assert(basis->order == 3);
		ufbxwt_assert(basis->topology == UFBX_NURBS_TOPOLOGY_OPEN);
		ufbxwt_assert(basis->knot_vector.count == ufbxwt_arraycount(knots));
		for (size_t i = 0; i < ufbxwt_arraycount(knots); i++) {
			ufbxwt_assert(basis->knot_vector.data[i] == knots[i]);
		}
	}

	ufbx_vec4 points[] = {
		{ -1.0f, 0.0f, -1.0f, 1.0f },
		{ 0.0f, -1.0f, -1.0f, 1.0f },
		{ +1.0f, 0.0f, -1.0f, 1.0f },
		{ -1.0f, 1.0f, 0.0f, 1.0f },
		{ 0.0f, 2.0f, 0.0f, 1.0f },
		{ +1.0f, 1.0f, 0.0f, 1.0f },
		{ -1.0f, 0.0f, 1.0f, 1.0f },
		{ 0.0f, -1.0f, 1.0f, 1.0f },
		{ +1.0f, 0.0f, 1.0f, 1.0f },
	};
	ufbxwt_assert(surface->num_control_points_u == 3);
	ufbxwt_assert(surface->num_control_points_v == 3);
	ufbxwt_assert(surface->control_points.count == ufbxwt_arraycount(points));
	for (size_t i = 0; i < ufbxwt_arraycount(points); i++) {
		ufbxwt_assert_close_uvec4(err, surface->control_points.data[i], points[i]);
	}

	ufbxwt_assert(node->materials.count == 1);
	ufbx_dom_node *layer = ufbx_dom_find(surface->element.dom_node, "LayerElementMaterial");
	ufbxwt_assert(layer);
	ufbx_int32_list materials = ufbx_dom_as_int32_list(ufbx_dom_find(layer, "Materials"));
	ufbxwt_assert(materials.count == 1);
	ufbxwt_assert(materials.data[0] == 0);
}
#endif
