#include "Qix.hpp"
#include "IGraphic.hpp"
#include "constants.hpp"
#include "score.hpp"
#include <csignal>
#include <iostream>
#include <string>


namespace {

constexpr float MOVE_STEP = 0.01f;
constexpr float EPSILON = 0.0005f;
constexpr auto INVINCIBILITY_DURATION = std::chrono::milliseconds(1500);

arcade::vector2f addPoint(arcade::vector2f a, arcade::vector2f b)
{
    return {a.x + b.x, a.y + b.y};
}

arcade::vector2f subPoint(arcade::vector2f a, arcade::vector2f b)
{
    return {a.x - b.x, a.y - b.y};
}

arcade::vector2f mulPoint(arcade::vector2f a, float factor)
{
    return {a.x * factor, a.y * factor};
}

float dotPoint(arcade::vector2f a, arcade::vector2f b)
{
    return a.x * b.x + a.y * b.y;
}

float crossPoint(arcade::vector2f a, arcade::vector2f b)
{
    return a.x * b.y - a.y * b.x;
}

float lengthPoint(arcade::vector2f a)
{
    return std::hypot(a.x, a.y);
}

arcade::vector2f normalizePoint(arcade::vector2f a)
{
    float len = lengthPoint(a);

    if (len <= EPSILON)
        return {0.0f, 0.0f};
    return {a.x / len, a.y / len};
}

bool samePoint(arcade::vector2f a, arcade::vector2f b)
{
    return std::fabs(a.x - b.x) <= EPSILON && std::fabs(a.y - b.y) <= EPSILON;
}

bool pointOnSegment(arcade::vector2f point, arcade::vector2f a, arcade::vector2f b)
{
    arcade::vector2f ap = subPoint(point, a);
    arcade::vector2f ab = subPoint(b, a);
    float dot = dotPoint(ap, ab);
    float lenSq = dotPoint(ab, ab);

    if (std::fabs(crossPoint(ap, ab)) > EPSILON)
        return false;
    if (lenSq <= EPSILON)
        return samePoint(point, a);
    return dot >= -EPSILON && dot <= lenSq + EPSILON;
}

bool pointInPolygon(arcade::vector2f point, const std::vector<arcade::vector2f>& polygon)
{
    bool inside = false;

    if (polygon.size() < 3)
        return false;
    for (std::size_t i = 0, j = polygon.size() - 1; i < polygon.size(); j = i++) {
        if (pointOnSegment(point, polygon[j], polygon[i]))
            return true;
        bool intersect = ((polygon[i].y > point.y) != (polygon[j].y > point.y)) &&
            (point.x < (polygon[j].x - polygon[i].x) * (point.y - polygon[i].y) / (polygon[j].y - polygon[i].y) + polygon[i].x);
        if (intersect)
            inside = !inside;
    }
    return inside;
}

float polygonArea(const std::vector<arcade::vector2f>& polygon)
{
    float area = 0.0f;

    if (polygon.size() < 3)
        return 0.0f;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const arcade::vector2f& current = polygon[i];
        const arcade::vector2f& next = polygon[(i + 1) % polygon.size()];

        area += current.x * next.y - next.x * current.y;
    }
    return std::fabs(area) * 0.5f;
}

std::vector<arcade::vector2f> cleanPolygon(std::vector<arcade::vector2f> polygon)
{
    std::vector<arcade::vector2f> result;
    bool changed = true;

    for (const arcade::vector2f& point : polygon) {
        if (result.empty() || !samePoint(result.back(), point))
            result.push_back(point);
    }
    if (result.size() > 1 && samePoint(result.front(), result.back()))
        result.pop_back();
    while (changed && result.size() >= 3) {
        changed = false;
        for (std::size_t i = 0; i < result.size(); ++i) {
            const arcade::vector2f& prev = result[(i + result.size() - 1) % result.size()];
            const arcade::vector2f& current = result[i];
            const arcade::vector2f& next = result[(i + 1) % result.size()];

            if (pointOnSegment(current, prev, next)) {
                result.erase(result.begin() + static_cast<long>(i));
                changed = true;
                break;
            }
        }
    }
    return result;
}

bool segmentIntersection(arcade::vector2f p1, arcade::vector2f p2, arcade::vector2f q1, arcade::vector2f q2, float& t, arcade::vector2f& point)
{
    arcade::vector2f r = subPoint(p2, p1);
    arcade::vector2f s = subPoint(q2, q1);
    float denominator = crossPoint(r, s);

    if (std::fabs(denominator) <= EPSILON)
        return false;
    float localT = crossPoint(subPoint(q1, p1), s) / denominator;
    float localU = crossPoint(subPoint(q1, p1), r) / denominator;

    if (localT < -EPSILON || localT > 1.0f + EPSILON)
        return false;
    if (localU < -EPSILON || localU > 1.0f + EPSILON)
        return false;
    t = std::clamp(localT, 0.0f, 1.0f);
    point = addPoint(p1, mulPoint(r, t));
    return true;
}

arcade::CollisionData firstCollision(arcade::vector2f from, arcade::vector2f to, const std::vector<arcade::vector2f>& polygon)
{
    arcade::CollisionData result;
    float t = 0.0f;

    for (std::size_t i = 0; i < polygon.size(); ++i) {
        arcade::vector2f a = polygon[i];
        arcade::vector2f b = polygon[(i + 1) % polygon.size()];
        arcade::vector2f point = {0.0f, 0.0f};

        if (!segmentIntersection(from, to, a, b, t, point))
            continue;
        if (t <= EPSILON)
            continue;
        if (!result.hit || t < result.t) {
            result.hit = true;
            result.t = t;
            result.point = point;
            result.edgeStart = a;
            result.edgeEnd = b;
        }
    }
    return result;
}

arcade::vector2f reflectVelocity(arcade::vector2f velocity, arcade::vector2f edgeStart, arcade::vector2f edgeEnd)
{
    arcade::vector2f edge = subPoint(edgeEnd, edgeStart);
    arcade::vector2f normal = normalizePoint({-edge.y, edge.x});
    float projection = dotPoint(velocity, normal);
    arcade::vector2f reflected = subPoint(velocity, mulPoint(normal, 2.0f * projection));

    if (lengthPoint(reflected) <= EPSILON)
        return {-velocity.x, -velocity.y};
    return reflected;
}

float angleFromVector(arcade::vector2f value)
{
    float angle = std::atan2(value.y, value.x) * 180.0f / static_cast<float>(M_PI);

    if (angle < 0.0f)
        angle += 360.0f;
    return angle;
}

std::size_t pointIndex(const std::vector<arcade::vector2f>& points, arcade::vector2f target)
{
    for (std::size_t i = 0; i < points.size(); ++i) {
        if (samePoint(points[i], target))
            return i;
    }
    return points.size();
}

std::vector<arcade::vector2f> augmentBoundary(const std::vector<arcade::vector2f>& polygon, arcade::vector2f start, arcade::vector2f end)
{
    std::vector<arcade::vector2f> result;

    for (std::size_t i = 0; i < polygon.size(); ++i) {
        arcade::vector2f a = polygon[i];
        arcade::vector2f b = polygon[(i + 1) % polygon.size()];
        std::vector<std::pair<float, arcade::vector2f>> inserts;
        auto pushPoint = [&](arcade::vector2f point) {
            if (!pointOnSegment(point, a, b))
                return;
            if (samePoint(point, a) || samePoint(point, b))
                return;
            float denom = std::fabs(b.x - a.x) >= std::fabs(b.y - a.y) ? (b.x - a.x) : (b.y - a.y);
            float localT = denom == 0.0f ? 0.0f : (std::fabs(b.x - a.x) >= std::fabs(b.y - a.y) ? (point.x - a.x) / denom : (point.y - a.y) / denom);

            inserts.push_back({localT, point});
        };

        if (result.empty() || !samePoint(result.back(), a))
            result.push_back(a);
        pushPoint(start);
        pushPoint(end);
        std::sort(inserts.begin(), inserts.end(), [](const auto& left, const auto& right) {
            return left.first < right.first;
        });
        for (const auto& inserted : inserts) {
            if (!samePoint(result.back(), inserted.second))
                result.push_back(inserted.second);
        }
    }
    return result;
}

std::vector<arcade::vector2f> pathBetween(const std::vector<arcade::vector2f>& boundary, std::size_t from, std::size_t to)
{
    std::vector<arcade::vector2f> path;
    std::size_t index = from;

    if (boundary.empty() || from >= boundary.size() || to >= boundary.size())
        return path;
    path.push_back(boundary[index]);
    while (index != to) {
        index = (index + 1) % boundary.size();
        if (!samePoint(path.back(), boundary[index]))
            path.push_back(boundary[index]);
        if (path.size() > boundary.size() + 1)
            break;
    }
    return path;
}

std::vector<arcade::vector2f> reversePath(std::vector<arcade::vector2f> path)
{
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<arcade::vector2f> mergePaths(std::vector<arcade::vector2f> first, const std::vector<arcade::vector2f>& second)
{
    for (const arcade::vector2f& point : second) {
        if (first.empty() || !samePoint(first.back(), point))
            first.push_back(point);
    }
    return first;
}

bool segmentHitsTrail(const std::vector<arcade::vector2f>& trail, arcade::vector2f from, arcade::vector2f to)
{
    if (trail.size() < 2)
        return false;
    for (std::size_t i = 1; i + 1 < trail.size(); ++i) {
        float t = 0.0f;
        arcade::vector2f point = {0.0f, 0.0f};

        if (!segmentIntersection(from, to, trail[i - 1], trail[i], t, point))
            continue;
        if (samePoint(point, from) || samePoint(point, trail[i]) || samePoint(point, trail[i - 1]))
            continue;
        return true;
    }
    return false;
}

float polygonPerimeter(const std::vector<arcade::vector2f>& polygon)
{
    float perimeter = 0.0f;

    if (polygon.size() < 2)
        return 0.0f;
    for (std::size_t i = 0; i < polygon.size(); ++i)
        perimeter += lengthPoint(subPoint(polygon[(i + 1) % polygon.size()], polygon[i]));
    return perimeter;
}

arcade::vector2f closestPointOnSegment(arcade::vector2f point, arcade::vector2f a, arcade::vector2f b)
{
    arcade::vector2f ab = subPoint(b, a);
    float abLenSq = dotPoint(ab, ab);

    if (abLenSq <= EPSILON)
        return a;
    float t = dotPoint(subPoint(point, a), ab) / abLenSq;
    t = std::clamp(t, 0.0f, 1.0f);
    return addPoint(a, mulPoint(ab, t));
}

arcade::vector2f pointAtOffset(const std::vector<arcade::vector2f>& polygon, float offset)
{
    float perimeter = polygonPerimeter(polygon);
    float walked = 0.0f;

    if (polygon.empty())
        return {0.0f, 0.0f};
    if (polygon.size() == 1)
        return polygon.front();
    if (perimeter <= EPSILON)
        return polygon.front();
    while (offset < 0.0f)
        offset += perimeter;
    while (offset >= perimeter)
        offset -= perimeter;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        arcade::vector2f a = polygon[i];
        arcade::vector2f b = polygon[(i + 1) % polygon.size()];
        arcade::vector2f ab = subPoint(b, a);
        float edgeLen = lengthPoint(ab);

        if (walked + edgeLen >= offset - EPSILON) {
            float local = edgeLen <= EPSILON ? 0.0f : (offset - walked) / edgeLen;
            local = std::clamp(local, 0.0f, 1.0f);
            return addPoint(a, mulPoint(ab, local));
        }
        walked += edgeLen;
    }
    return polygon.front();
}

float closestOffsetOnPolygon(const std::vector<arcade::vector2f>& polygon, arcade::vector2f point)
{
    float bestDistance = 1000000.0f;
    float bestOffset = 0.0f;
    float walked = 0.0f;

    if (polygon.size() < 2)
        return 0.0f;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        arcade::vector2f a = polygon[i];
        arcade::vector2f b = polygon[(i + 1) % polygon.size()];
        arcade::vector2f candidate = closestPointOnSegment(point, a, b);
        float edgeLen = lengthPoint(subPoint(b, a));
        float localOffset = walked + lengthPoint(subPoint(candidate, a));
        float localDistance = lengthPoint(subPoint(candidate, point));

        if (localDistance < bestDistance) {
            bestDistance = localDistance;
            bestOffset = localOffset;
        }
        walked += edgeLen;
    }
    return bestOffset;
}
}

void arcade::Qix::SparxEntity::placeOnArena(const std::vector<arcade::vector2f>& arena)
{
    float perimeter = polygonPerimeter(arena);

    if (arena.size() < 2 || perimeter <= EPSILON)
        return;
    if (this->_placed)
        this->_offset = closestOffsetOnPolygon(arena, this->_sparxCurrentPos);
    this->_placed = true;
    while (this->_offset < 0.0f)
        this->_offset += perimeter;
    while (this->_offset >= perimeter)
        this->_offset -= perimeter;
    this->_sparxCurrentPos = pointAtOffset(arena, this->_offset);
}

void arcade::Qix::SparxEntity::tick(const std::vector<arcade::vector2f>& arena)
{
    float perimeter = polygonPerimeter(arena);

    if (arena.size() < 2 || perimeter <= EPSILON)
        return;
    this->_offset += this->_speed * static_cast<float>(this->_direction);
    while (this->_offset < 0.0f)
        this->_offset += perimeter;
    while (this->_offset >= perimeter)
        this->_offset -= perimeter;
    this->_sparxCurrentPos = pointAtOffset(arena, this->_offset);
}

arcade::vector2f arcade::Qix::SparxEntity::getCurrentPos() const
{
    return this->_sparxCurrentPos;
}

void arcade::Qix::refreshAreaState()
{
    this->_remainingArea = polygonArea(this->_arena);
    if (this->_initialArea <= EPSILON) {
        this->_occupiedArea = 0;
        this->_win = false;
        return;
    }
    float capturedRatio = 1.0f - (this->_remainingArea / this->_initialArea);
    capturedRatio = std::clamp(capturedRatio, 0.0f, 1.0f);
    this->_occupiedArea = static_cast<int>(std::round(capturedRatio * 100.0f));
    this->_win = this->_occupiedArea >= 75;
}

arcade::Qix::Qix(Engine& engine) : arcade::AGame(engine)
{
    this->_initialArea = polygonArea(this->_arena);
    this->refreshAreaState();
    float perimeter = polygonPerimeter(this->_arena);
    float baseOffset = perimeter * 0.5f;
    float spacing = 0.05f;
    for (int i = 0; i < this->_sparxsNumber; ++i) {
        float shift = (static_cast<float>(i) - (static_cast<float>(this->_sparxsNumber - 1) / 2.0f)) * spacing;
        int direction = (i % 2 == 0) ? 1 : -1;
        this->_sparxs.emplace_back(baseOffset + shift, direction);
        this->_sparxs.back().placeOnArena(this->_arena);
    }
}

bool arcade::Qix::isInvincible() const
{
    return std::chrono::steady_clock::now() < this->_invincibilityEnd;
}

arcade::vector2f arcade::Qix::snapPointOnArena(arcade::vector2f point) const
{
    arcade::vector2f bestPoint = point;
    float bestDistance = 1000000.0f;

    if (this->_arena.empty())
        return point;
    for (std::size_t i = 0; i < this->_arena.size(); ++i) {
        arcade::vector2f candidate = closestPointOnSegment(point, this->_arena[i], this->_arena[(i + 1) % this->_arena.size()]);
        float currentDistance = lengthPoint(subPoint(candidate, point));

        if (currentDistance < bestDistance) {
            bestDistance = currentDistance;
            bestPoint = candidate;
        }
    }
    return bestPoint;
}

void arcade::Qix::QixEntity::updateQix(const std::vector<arcade::vector2f>& arena)
{
    constexpr float step = 0.03f;
    auto& positions = std::get<0>(this->_qix);
    auto& angles = std::get<1>(this->_qix);
    auto& colors = std::get<2>(this->_qix);

    if (positions.size() >= static_cast<std::size_t>(this->_qixSize)) {
        positions.pop();
        angles.pop();
        colors.pop();
    }
    if (this->_timeToNextRGB == 0) {
        this->_rgbIndex = (this->_rgbIndex + 1) % 3;
        this->_timeToNextRGB = 6;
        this->_currentColor = this->_colors[this->_rgbIndex];
    }

    this->nextAngle += RandomAngle::nextValue();
    while (this->nextAngle < 0)
        this->nextAngle += 360;
    while (this->nextAngle >= 360)
        this->nextAngle -= 360;

    arcade::vector2f velocity = {
        std::cos(static_cast<float>(this->nextAngle) * static_cast<float>(M_PI) / 180.0f) * step,
        std::sin(static_cast<float>(this->nextAngle) * static_cast<float>(M_PI) / 180.0f) * step
    };
    arcade::vector2f currentPos = this->_currentPos;

    for (int bounce = 0; bounce < 4; ++bounce) {
        arcade::vector2f target = addPoint(currentPos, velocity);
        CollisionData collision = firstCollision(currentPos, target, arena);

        if (!collision.hit && pointInPolygon(target, arena)) {
            currentPos = target;
            break;
        }
        if (!collision.hit) {
            velocity = {-velocity.x, -velocity.y};
            continue;
        }
        arcade::vector2f reflected = reflectVelocity(velocity, collision.edgeStart, collision.edgeEnd);
        arcade::vector2f direction = normalizePoint(reflected);
        float remaining = step * (1.0f - collision.t);

        currentPos = addPoint(collision.point, mulPoint(direction, EPSILON * 4.0f));
        velocity = mulPoint(direction, remaining);
        if (bounce == 3)
            currentPos = addPoint(currentPos, velocity);
    }
    if (!pointInPolygon(currentPos, arena))
        currentPos = this->_currentPos;
    this->_currentPos = currentPos;
    if (lengthPoint(velocity) > EPSILON)
        this->nextAngle = static_cast<int>(std::round(angleFromVector(velocity)));

    float displayAngle = static_cast<float>(this->nextAngle) + 60.0f;
    while (displayAngle >= 360.0f)
        displayAngle -= 360.0f;
    arcade::vector2f drawDirection = {
        std::cos(displayAngle * static_cast<float>(M_PI) / 180.0f),
        std::sin(displayAngle * static_cast<float>(M_PI) / 180.0f)
    };
    arcade::vector2f startPos = {
        this->_currentPos.x - drawDirection.x * (QIX_LENGHT / 2.0f),
        this->_currentPos.y - drawDirection.y * (QIX_LENGHT / 2.0f)
    };

    positions.push(startPos);
    angles.push(static_cast<int>(std::round(displayAngle)));
    colors.push(this->_currentColor);
    this->_timeToNextRGB -= 1;
}

std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> arcade::Qix::QixEntity::getQix() const
{
    return this->_qix;
}

arcade::vector2f arcade::Qix::QixEntity::getCurrentPos() const
{
    return this->_currentPos;
}

float arcade::Qix::distance(arcade::vector2f a, arcade::vector2f b) const
{
    return std::hypot(b.x - a.x, b.y - a.y);
}

float arcade::Qix::pointSegmentDistance(arcade::vector2f p, arcade::vector2f a, arcade::vector2f b) const
{
    float abx = b.x - a.x;
    float aby = b.y - a.y;
    float apx = p.x - a.x;
    float apy = p.y - a.y;
    float abLenSq = abx * abx + aby * aby;

    if (abLenSq == 0.0f)
        return distance(p, a);
    float t = (apx * abx + apy * aby) / abLenSq;
    t = std::clamp(t, 0.0f, 1.0f);
    arcade::vector2f closest = {
        a.x + t * abx,
        a.y + t * aby
    };
    return distance(p, closest);
}

bool arcade::Qix::qixCollision(arcade::vector2f start, float angleDeg) const
{
    float rad = angleDeg * static_cast<float>(M_PI) / 180.0f;
    arcade::vector2f end = {
        start.x + std::cos(rad) * QIX_LENGHT,
        start.y + std::sin(rad) * QIX_LENGHT
    };

    return pointSegmentDistance(this->_markerCurrentPos, start, end) <= QIX_LENGHT / 2.0f;
}

bool arcade::Qix::qixTrailCollision(arcade::vector2f start, float angleDeg) const
{
    float rad = angleDeg * static_cast<float>(M_PI) / 180.0f;
    float t = 0.0f;

    arcade::vector2f end = {
        start.x + std::cos(rad) * QIX_LENGHT,
        start.y + std::sin(rad) * QIX_LENGHT
    };
    if (!this->_isDrawing || this->_drawnLine.size() < 2)
        return false;
    for (std::size_t i = 1; i < this->_drawnLine.size(); ++i) {
        arcade::vector2f point = {0.0f, 0.0f};

        if (segmentIntersection(start, end, this->_drawnLine[i - 1], this->_drawnLine[i], t, point))
            return true;
    }
    return false;
}

bool arcade::Qix::isPointInsideArena(arcade::vector2f point) const
{
    return pointInPolygon(point, this->_arena);
}

bool arcade::Qix::isPointOnArena(arcade::vector2f point) const
{
    for (std::size_t i = 0; i < this->_arena.size(); ++i) {
        if (pointOnSegment(point, this->_arena[i], this->_arena[(i + 1) % this->_arena.size()]))
            return true;
    }
    return false;
}

bool arcade::Qix::isValidMove(arcade::vector2f from, arcade::vector2f to) const
{
    arcade::vector2f delta = subPoint(to, from);
    CollisionData collision = firstCollision(from, to, this->_arena);

    for (int i = 1; i <= 8; ++i) {
        float t = static_cast<float>(i) / 8.0f;
        arcade::vector2f sample = addPoint(from, mulPoint(delta, t));
        if (!this->isPointInsideArena(sample))
            return false;
    }
    if (!collision.hit)
        return true;
    return samePoint(collision.point, to);
}

void arcade::Qix::resetMarker()
{
    if (!this->_arena.empty() && this->isPointOnArena(this->_markerStartLinePos))
        this->_markerCurrentPos = this->_markerStartLinePos;
    else if (!this->_arena.empty())
        this->_markerCurrentPos = this->_arena.front();
    this->_markerStartLinePos = this->_markerCurrentPos;
    this->_drawnLine.clear();
    this->_isDrawing = false;
}

void arcade::Qix::killMarker()
{
    if (this->_dead || this->isInvincible())
        return;
    this->_dead = true;
    this->_remainingLives -= 1;
    this->_invincibilityEnd = std::chrono::steady_clock::now() + INVINCIBILITY_DURATION;
    this->resetMarker();
}

float arcade::Qix::computeArenaArea() const
{
    return polygonArea(this->_arena);
}

int arcade::Qix::getScore() const
{
    return std::clamp(this->_occupiedArea * 10, 0, 1000);
}

void arcade::Qix::saveScoreIfNeeded()
{
    if (this->_scoreSaved || (!this->_win && this->_remainingLives > 0))
        return;
    arcade::ScoreUtils::saveScore("qix", this->_engine.getUsername(), this->getScore());
    this->_scoreSaved = true;
}

void arcade::Qix::captureArea()
{
    if (this->_drawnLine.size() < 2) {
        this->resetMarker();
        return;
    }

    arcade::vector2f start = this->snapPointOnArena(this->_drawnLine.front());
    arcade::vector2f end = this->snapPointOnArena(this->_drawnLine.back());
    std::vector<arcade::vector2f> boundary;
    std::size_t startIndex = 0;
    std::size_t endIndex = 0;
    std::vector<arcade::vector2f> pathStartToEnd;
    std::vector<arcade::vector2f> pathEndToStart;
    std::vector<arcade::vector2f> firstCandidate;
    std::vector<arcade::vector2f> secondCandidate;
    float firstArea = 0.0f;
    float secondArea = 0.0f;
    bool firstContainsQix = false;
    bool secondContainsQix = false;
    this->_drawnLine.front() = start;
    this->_drawnLine.back() = end;
    boundary = augmentBoundary(this->_arena, start, end);
    startIndex = pointIndex(boundary, start);
    endIndex = pointIndex(boundary, end);

    if (startIndex >= boundary.size() || endIndex >= boundary.size()) {
        this->resetMarker();
        return;
    }
    pathStartToEnd = pathBetween(boundary, startIndex, endIndex);
    pathEndToStart = pathBetween(boundary, endIndex, startIndex);
    firstCandidate = cleanPolygon(mergePaths(this->_drawnLine, pathEndToStart));
    secondCandidate = cleanPolygon(mergePaths(reversePath(this->_drawnLine), pathStartToEnd));
    firstArea = polygonArea(firstCandidate);
    secondArea = polygonArea(secondCandidate);
    firstContainsQix = pointInPolygon(this->_qix.getCurrentPos(), firstCandidate);
    secondContainsQix = pointInPolygon(this->_qix.getCurrentPos(), secondCandidate);

    if (firstArea <= EPSILON || secondArea <= EPSILON) {
        this->resetMarker();
        return;
    }
    if (firstContainsQix == secondContainsQix)
        firstContainsQix = firstArea >= secondArea;
    if (firstContainsQix)
        this->_arena = firstCandidate;
    else
        this->_arena = secondCandidate;
    this->refreshAreaState();
    for (auto& sparx : this->_sparxs)
        sparx.placeOnArena(this->_arena);
    this->_markerCurrentPos = end;
    this->_markerStartLinePos = end;
    this->_drawnLine.clear();
    this->_isDrawing = false;
}

void arcade::Qix::moveMarker(arcade::vector2f delta)
{
    arcade::vector2f nextPos = {
        this->_markerCurrentPos.x + delta.x,
        this->_markerCurrentPos.y + delta.y
    };
    CollisionData collision = firstCollision(this->_markerCurrentPos, nextPos, this->_arena);
    bool nextInside = this->isPointInsideArena(nextPos);
    bool nextOnArena = nextInside && this->isPointOnArena(nextPos);

    if (!this->_isDrawing) {
        if (nextOnArena) {
            this->_markerCurrentPos = this->snapPointOnArena(nextPos);
            this->_markerStartLinePos = this->_markerCurrentPos;
            return;
        }
        if (!nextInside)
            return;
        this->_markerCurrentPos = this->snapPointOnArena(this->_markerCurrentPos);
        this->_isDrawing = true;
        this->_markerStartLinePos = this->_markerCurrentPos;
        this->_drawnLine.clear();
        this->_drawnLine.push_back(this->_markerCurrentPos);
        this->_drawnLine.push_back(nextPos);
        this->_markerCurrentPos = nextPos;
        return;
    }
    if (!nextInside) {
        if (!collision.hit)
            return;
        arcade::vector2f snapped = this->snapPointOnArena(collision.point);

        if (segmentHitsTrail(this->_drawnLine, this->_markerCurrentPos, snapped)) {
            this->killMarker();
            return;
        }
        if (this->_drawnLine.empty() || !samePoint(this->_drawnLine.back(), snapped))
            this->_drawnLine.push_back(snapped);
        this->_markerCurrentPos = snapped;
        this->captureArea();
        return;
    }
    if (!this->isValidMove(this->_markerCurrentPos, nextPos))
        return;
    if (segmentHitsTrail(this->_drawnLine, this->_markerCurrentPos, nextPos)) {
        this->killMarker();
        return;
    }
    if (nextOnArena)
        nextPos = this->snapPointOnArena(nextPos);
    if (this->_drawnLine.empty() || !samePoint(this->_drawnLine.back(), nextPos))
        this->_drawnLine.push_back(nextPos);
    this->_markerCurrentPos = nextPos;
    if (nextOnArena)
        this->captureArea();
}

void arcade::Qix::update(long deltaTime)
{
    (void)deltaTime;
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    this->saveScoreIfNeeded();
    if (!this->_win && this->_remainingLives > 0) {
        if (!this->_dead)
            this->_qix.updateQix(this->_arena);
        for (auto& sparx : this->_sparxs) {
            sparx.tick(this->_arena);
            if (!this->isInvincible() && this->distance(sparx.getCurrentPos(), this->_markerCurrentPos) <= 0.015f)
                this->killMarker();
        }
        this->_dead = false;
    }
    event = graphic->listen();
    if (event.empty())
        return;
    for (; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit) {
            this->_engine.switchToMenu();
            return;
        }
        if (event.front().type == arcade::EventType::Key && event.front().status) {
            if (event.front().key == ARCADE_KEY_ESCAPE) {
                this->_engine.stopEngine();
                return;
            }
            if (event.front().key == ARCADE_KEY_RESTART) {
                this->_engine.restartGame();
                return;
            }
            if (event.front().key == ARCADE_KEY_NEXT_GAME) {
                this->_engine.nextGame();
                return;
            }
            if (event.front().key == ARCADE_KEY_NEXT_GRAPHIC) {
                this->_engine.nextGraphic();
                return;
            }
            if (!this->_win && this->_remainingLives > 0) {
                switch (event.front().key) {
                    case ARCADE_KEY_LEFT:
                        this->moveMarker({-MOVE_STEP, 0.0f});
                        break;
                    case ARCADE_KEY_RIGHT:
                        this->moveMarker({MOVE_STEP, 0.0f});
                        break;
                    case ARCADE_KEY_DOWN:
                        this->moveMarker({0.0f, MOVE_STEP});
                        break;
                    case ARCADE_KEY_UP:
                        this->moveMarker({0.0f, -MOVE_STEP});
                        break;
                    case ARCADE_KEY_ENTER:
                    default:
                        break;
                }
            }
        }
    }
}

void arcade::Qix::draw()
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();

    if (!graphic || !graphic->isOpen())
        return;
    this->saveScoreIfNeeded();
    graphic->clear();
    if (this->_win) {
        graphic->drawText("You won!", {0.5f, 0.5f}, {0, 255, 0});
        graphic->update();
        return;
    }
    if (this->_remainingLives <= 0) {
        graphic->drawText("Game over", {0.5f, 0.5f}, {255, 0, 0});
        graphic->update();
        return;
    }
    for (std::size_t i = 0; i < this->_arena.size(); ++i) {
        arcade::vector2f start = this->_arena[i];
        arcade::vector2f end = this->_arena[(i + 1) % this->_arena.size()];
        float angle = angleFromVector(subPoint(end, start));

        graphic->drawLine(start, this->distance(start, end), {255, 255, 255}, angle);
    }
    for (std::size_t i = 1; i < this->_drawnLine.size(); ++i) {
        arcade::vector2f start = this->_drawnLine[i - 1];
        arcade::vector2f end = this->_drawnLine[i];
        float angle = angleFromVector(subPoint(end, start));

        graphic->drawLine(start, this->distance(start, end), {255, 255, 0}, angle);
    }

    bool showMarker = !this->isInvincible() ||
        ((std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count() / 120) % 2 == 0);

    if (showMarker) {
        arcade::vector2f center = this->_markerCurrentPos;
        float r = 0.01f;
        float side = r * M_PI / 2;
        arcade::vector2f top = {center.x, center.y - r};
        arcade::vector2f right = {center.x + r, center.y};
        arcade::vector2f bottom = {center.x, center.y + r};
        arcade::vector2f left = {center.x - r, center.y};
        graphic->drawLine(top, side, {255, 0, 0}, 45.0f);
        graphic->drawLine(right, side, {255, 0, 0}, 135.0f);
        graphic->drawLine(bottom, side, {255, 0, 0}, 225.0f);
        graphic->drawLine(left, side, {255, 0, 0}, 315.0f);
    }

    auto [positions, angles, colors] = this->getQix();
    while (!positions.empty() && !angles.empty() && !colors.empty()) {
        graphic->drawLine(positions.front(), QIX_LENGHT, colors.front(), static_cast<float>(angles.front()));
        bool markerOnBorder = this->isPointOnArena(this->_markerCurrentPos);
        bool qixHitsPlayer = !markerOnBorder && this->qixCollision(positions.front(), static_cast<float>(angles.front()));
        bool qixHitsTrail = this->_isDrawing && this->qixTrailCollision(positions.front(), static_cast<float>(angles.front()));
        if (!this->_dead && (qixHitsPlayer || qixHitsTrail))
            this->killMarker();
        positions.pop();
        angles.pop();
        colors.pop();
    }
    for (const auto& sparx : this->_sparxs) {
        arcade::vector2f pos = sparx.getCurrentPos();
        float s = 0.007f;
        float len = s * 2.0f * 1.4f;
        graphic->drawLine({pos.x - s, pos.y - s}, len, {255, 128, 0}, 45.0f);
        graphic->drawLine({pos.x + s, pos.y - s}, len, {255, 128, 0}, 135.0f);
    }
    graphic->drawText("Area: " + std::to_string(this->_occupiedArea) + "%", {0.10f, 0.03f}, {255, 255, 255});
    graphic->drawText("Lives: " + std::to_string(std::max(this->_remainingLives, 0)), {0.78f, 0.03f}, {255, 255, 255});
    graphic->update();
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GAME;
    }

    arcade::IGame *factory(arcade::Engine& engine)
    {
        return new arcade::Qix(engine);
    }
}
