#include "../includes/systems/block.hpp"

std::vector<Match> FindMatches(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX)
{
    int rows = grid.size();
    int cols = grid[0].size();
    std::vector<Match> matches;

    Color color = ecs.GetComponent<ColorComponent>(grid[clickedY][clickedX]).color;

    int startX = clickedX;
    while (startX > 0 && ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[clickedY][startX - 1]).color, color))
        startX--;

    int endX = clickedX;
    while (endX < cols - 1 && ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[clickedY][endX + 1]).color, color))
        endX++;

    if (endX - startX + 1 >= 3)
    {
        Match m;
        for (int x = startX; x <= endX; ++x)
            m.positions.push_back({clickedY, x});
        matches.push_back(m);
    }

    int startY = clickedY;
    while (startY > 0 && ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[startY - 1][clickedX]).color, color))
        startY--;

    int endY = clickedY;
    while (endY < rows - 1 && ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[endY + 1][clickedX]).color, color))
        endY++;

    if (endY - startY + 1 >= 3)
    {
        Match m;
        for (int y = startY; y <= endY; ++y)
            m.positions.push_back({y, clickedX});
        matches.push_back(m);
    }

    return matches;
}

std::vector<Match> FindBorderMatches(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX)
{
    std::vector<Match> matches;
    int rows = grid.size();
    int cols = grid[0].size();
    Color baseColor = ecs.GetComponent<ColorComponent>(grid[clickedY][clickedX]).color;

    int layer = 0;
    bool canExpand = true;
    std::vector<std::pair<int, int>> lastValidBorder;

    while (canExpand)
    {
        int top = clickedY - layer;
        int bottom = clickedY + layer;
        int left = clickedX - layer;
        int right = clickedX + layer;

        if (top < 0 || bottom >= rows || left < 0 || right >= cols)
            break;

        std::vector<std::pair<int, int>> currentBorder;

        for (int x = left; x <= right; ++x)
            currentBorder.push_back({top, x});

        for (int x = left; x <= right; ++x)
            currentBorder.push_back({bottom, x});

        for (int y = top + 1; y < bottom; ++y)
            currentBorder.push_back({y, left});

        for (int y = top + 1; y < bottom; ++y)
            currentBorder.push_back({y, right});

        bool allSame = true;
        for (auto [y, x] : currentBorder)
        {
            if (!ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[y][x]).color, baseColor))
            {
                allSame = false;
                break;
            }
        }

        if (allSame)
        {
            lastValidBorder = currentBorder;
            layer++;
        }
        else
        {
            canExpand = false;
        }
    }

    if (!lastValidBorder.empty())
    {
        Match m;
        for (auto pos : lastValidBorder)
            m.positions.push_back(pos);
        matches.push_back(m);
    }

    return matches;
}

void FloodFillSameColor(ECS &ecs, const std::vector<std::vector<Entity>> &grid,
                        int y, int x, Color baseColor,
                        std::vector<std::pair<int, int>> &result,
                        std::vector<std::vector<bool>> &visited)
{
    int rows = grid.size();
    int cols = grid[0].size();

    if (y < 0 || y >= rows || x < 0 || x >= cols)
        return;
    if (visited[y][x])
        return;

    if (!ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[y][x]).color, baseColor))
        return;

    visited[y][x] = true;
    result.push_back({y, x});

    FloodFillSameColor(ecs, grid, y - 1, x, baseColor, result, visited);
    FloodFillSameColor(ecs, grid, y + 1, x, baseColor, result, visited);
    FloodFillSameColor(ecs, grid, y, x - 1, baseColor, result, visited);
    FloodFillSameColor(ecs, grid, y, x + 1, baseColor, result, visited);
}

std::vector<Match> FindConnectedColorGroup(ECS &ecs, const std::vector<std::vector<Entity>> &grid, int clickedY, int clickedX)
{
    std::vector<Match> matches;
    int rows = grid.size();
    int cols = grid[0].size();

    Color baseColor = ecs.GetComponent<ColorComponent>(grid[clickedY][clickedX]).color;

    std::vector<std::pair<int, int>> connected;
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));

    FloodFillSameColor(ecs, grid, clickedY, clickedX, baseColor, connected, visited);

    if (connected.size() > 2)
    {
        points += connected.size();
        Match m;
        m.positions = connected;
        matches.push_back(m);
    }

    return matches;
}

void CrushMatches(ECS &ecs, std::vector<std::vector<Entity>> &grid, const std::vector<Match> &matches)
{
    for (const auto &match : matches)
    {
        for (auto [y, x] : match.positions)
        {

            ecs.GetComponent<ColorComponent>(grid[y][x]).color = BLANK;
        }
    }
}

void DropBlocks(ECS &ecs, std::vector<std::vector<Entity>> &grid)
{
    int rows = grid.size();
    int cols = grid[0].size();
    for (int x = 0; x < cols; ++x)
    {
        for (int y = rows - 1; y > 0; --y)
        {
            if (ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[y][x]).color, BLANK))
            {

                for (int k = y - 1; k >= 0; --k)
                {
                    if (ColorIsEqual(ecs.GetComponent<ColorComponent>(grid[k][x]).color, BLANK) == false)
                    {
                        std::swap(ecs.GetComponent<ColorComponent>(grid[y][x]).color,
                                  ecs.GetComponent<ColorComponent>(grid[k][x]).color);
                        break;
                    }
                }
            }
        }
    }
}

void CreateBlockGrid(ECS &ecs, int screenWidth, int screenHeight, int blockWidth, int blockHeight, std::vector<std::vector<Entity>> &grid)
{
    Vector2 mousePosition = GetMousePosition();

    for (int y = 0; y < screenHeight / blockHeight; ++y)
    {
        for (int x = 0; x < screenWidth / blockWidth; ++x)
        {
            Entity e = y * (screenWidth / blockWidth) + x;
            RectangleComponent &rectComp = ecs.GetComponent<RectangleComponent>(e);
            ColorComponent &colorComp = ecs.GetComponent<ColorComponent>(e);

            DrawRectangleRec(rectComp.rect, colorComp.color);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePosition, rectComp.rect))
            {
                DrawRectangleLinesEx(rectComp.rect, 2.0f, WHITE);

                std::vector<Match> matches = FindConnectedColorGroup(ecs, grid, y, x);
                if (!matches.empty())
                {
                    CrushMatches(ecs, grid, matches);
                    DropBlocks(ecs, grid);
                }
            }
        }
    }
}
