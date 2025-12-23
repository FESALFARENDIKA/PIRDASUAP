<?php
header('Content-Type: application/json');
$conn = new mysqli("localhost", "root", "", "iot_pintu");

// Get parameters
$page = isset($_GET['page']) ? intval($_GET['page']) : 1;
$limit = isset($_GET['limit']) ? intval($_GET['limit']) : 20;
$startDate = isset($_GET['start_date']) ? $_GET['start_date'] : '';
$endDate = isset($_GET['end_date']) ? $_GET['end_date'] : '';
$startTime = isset($_GET['start_time']) ? $_GET['start_time'] : '';
$endTime = isset($_GET['end_time']) ? $_GET['end_time'] : '';
$status = isset($_GET['status']) ? $_GET['status'] : '';

$offset = ($page - 1) * $limit;

// Build WHERE clause
$whereConditions = [];
$filterParams = [];
$filterTypes = '';

if (!empty($startDate)) {
    $whereConditions[] = "DATE(waktu) >= ?";
    $filterParams[] = $startDate;
    $filterTypes .= 's';
}

if (!empty($endDate)) {
    $whereConditions[] = "DATE(waktu) <= ?";
    $filterParams[] = $endDate;
    $filterTypes .= 's';
}

if (!empty($startTime) && !empty($startDate)) {
    $whereConditions[] = "TIME(waktu) >= ?";
    $filterParams[] = $startTime;
    $filterTypes .= 's';
}

if (!empty($endTime) && !empty($endDate)) {
    $whereConditions[] = "TIME(waktu) <= ?";
    $filterParams[] = $endTime;
    $filterTypes .= 's';
}

if (!empty($status)) {
    $whereConditions[] = "status = ?";
    $filterParams[] = $status;
    $filterTypes .= 's';
}

$whereClause = !empty($whereConditions) ? "WHERE " . implode(" AND ", $whereConditions) : "";

// Get total count for pagination
$countQuery = "SELECT COUNT(*) as total FROM door_events $whereClause";
if (!empty($filterParams)) {
    $stmt = $conn->prepare($countQuery);
    $stmt->bind_param($filterTypes, ...$filterParams);
    $stmt->execute();
    $totalResult = $stmt->get_result();
    $total = $totalResult->fetch_assoc()['total'];
    $stmt->close();
} else {
    $totalResult = $conn->query($countQuery);
    $total = $totalResult->fetch_assoc()['total'];
}

// Get paginated data
$query = "SELECT * FROM door_events $whereClause ORDER BY id DESC LIMIT ? OFFSET ?";
$queryParams = array_merge($filterParams, [$limit, $offset]);
$queryTypes = $filterTypes . 'ii';

$stmt = $conn->prepare($query);
$stmt->bind_param($queryTypes, ...$queryParams);
$stmt->execute();
$result = $stmt->get_result();

$data = [];
while ($row = $result->fetch_assoc()) {
    $data[] = $row;
}

$stmt->close();
$conn->close();

echo json_encode([
    'data' => array_reverse($data),
    'pagination' => [
        'page' => $page,
        'limit' => $limit,
        'total' => $total,
        'total_pages' => ceil($total / $limit)
    ]
]);
?>
