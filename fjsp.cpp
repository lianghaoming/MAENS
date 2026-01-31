#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#include "functions.h"

typedef struct fjsp_operation_option
{
	int machine_id;
	int process_time;
} fjsp_operation_option;

typedef struct fjsp_operation
{
	std::vector<fjsp_operation_option> options;
} fjsp_operation;

typedef struct fjsp_job
{
	std::vector<fjsp_operation> operations;
} fjsp_job;

static int read_int(FILE *fp, int *value)
{
	return fscanf(fp, "%d", value);
}

void solve_fjsp(FILE *fp, const char *output_file)
{
	int job_num = 0;
	int machine_num = 0;
	if (read_int(fp, &job_num) != 1 || read_int(fp, &machine_num) != 1)
	{
		printf("Invalid FJSP instance header.\n");
		return;
	}

	std::vector<fjsp_job> jobs(job_num);
	for (int j = 0; j < job_num; j++)
	{
		int op_num = 0;
		if (read_int(fp, &op_num) != 1)
		{
			printf("Invalid FJSP instance at job %d.\n", j + 1);
			return;
		}
		jobs[j].operations.resize(op_num);
		for (int o = 0; o < op_num; o++)
		{
			int option_num = 0;
			if (read_int(fp, &option_num) != 1)
			{
				printf("Invalid FJSP instance at job %d operation %d.\n", j + 1, o + 1);
				return;
			}
			jobs[j].operations[o].options.resize(option_num);
			for (int k = 0; k < option_num; k++)
			{
				int machine_id = 0;
				int process_time = 0;
				if (read_int(fp, &machine_id) != 1 || read_int(fp, &process_time) != 1)
				{
					printf("Invalid FJSP option at job %d operation %d.\n", j + 1, o + 1);
					return;
				}
				jobs[j].operations[o].options[k].machine_id = machine_id;
				jobs[j].operations[o].options[k].process_time = process_time;
			}
		}
	}

	std::vector<int> machine_ready(machine_num + 1, 0);
	std::vector<int> job_ready(job_num, 0);

	FILE *out = fopen(output_file, "w");
	if (out == NULL)
	{
		printf("Failed to open output file: %s\n", output_file);
		return;
	}

	fprintf(out, "FJSP greedy schedule (min processing time option).\n");
	fprintf(out, "Jobs: %d, Machines: %d.\n\n", job_num, machine_num);

	int makespan = 0;
	for (int j = 0; j < job_num; j++)
	{
		for (size_t o = 0; o < jobs[j].operations.size(); o++)
		{
			const std::vector<fjsp_operation_option> &options = jobs[j].operations[o].options;
			int best_idx = -1;
			int best_time = INF;
			for (size_t k = 0; k < options.size(); k++)
			{
				if (options[k].process_time < best_time)
				{
					best_time = options[k].process_time;
					best_idx = (int)k;
				}
			}

			int machine_id = options[best_idx].machine_id;
			int start_time = std::max(job_ready[j], machine_ready[machine_id]);
			int finish_time = start_time + options[best_idx].process_time;

			job_ready[j] = finish_time;
			machine_ready[machine_id] = finish_time;
			if (finish_time > makespan)
			{
				makespan = finish_time;
			}

			fprintf(out,
				"Job %d Op %zu -> Machine %d, start %d, end %d, proc %d\n",
				j + 1,
				o + 1,
				machine_id,
				start_time,
				finish_time,
				options[best_idx].process_time);
		}
	}

	fprintf(out, "\nMakespan: %d\n", makespan);
	fclose(out);
}
