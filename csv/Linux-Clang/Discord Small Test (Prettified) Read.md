
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1872.36 | 0.0422063 | 1063.71ms | 6701 | 4890 | 10147.6 | 3413.11 | 0.173907 | 2.77103 | 11.1445 | 2.00537 | 0.000987766 | 4.3213e-05 | 8.57547e-06 | 1(Win) | true |
| simdjson (ondemand) | 1739.93 | 0.040319 | 1090.94ms | 6701 | 4890 | 10723.6 | 3672.88 | 0.356759 | 2.95537 | 11.6565 | 1.91837 | 0.000855746 | 5.03237e-05 | 1.13221e-05 | 2(Loss) | true |
