
----
### Random Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2893.48 | 0.100163 | 7321.95ms | 728486 | 160 | 9.25413e+06 | 240105 | 0.0187922 | 1.7518 | 8.72088 | 1.52155 | 0.00290721 | 0.00380153 | 7.39547e-06 | 1(Win) | true |
| simdjson (ondemand) | 2190.1 | 0.0335737 | 9337.82ms | 728486 | 640 | 7.25932e+06 | 317218 | 0.19028 | 2.31565 | 9.696 | 1.49868 | 0.00568194 | 0.00881538 | 6.93433e-06 | 2(Loss) | true |
