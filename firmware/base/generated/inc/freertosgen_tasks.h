#pragma once

/**
 * @brief Create and start all generated initialization and worker tasks.
 * @return void
 *
 * This function calls each task's Init and Create helper to ensure tasks are
 * created in a deterministic order.
 */
void CreateInitStartTasks(void);
