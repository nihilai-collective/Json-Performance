
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3379.36 | 0.0710528 | 1003.16ms | 8051 | 2560 | 6671.67 | 2272.04 | 0.0721229 | 1.53279 | 6.96522 | 1.20159 | 0.00185264 | 2.76557e-05 | 4.99744e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2570.28 | 0.161214 | 1080.68ms | 8051 | 30 | 695.771 | 2987.23 | 0.0557619 | 1.99598 | 9.37176 | 1.39026 | 0.00145324 | 4.5543e-05 | 2.07014e-05 | 2(Loss) | true |
| simdjson (reflection) | 2214.84 | 0.0594456 | 1142.04ms | 8051 | 2560 | 10871.6 | 3466.63 | 0.0503771 | 2.33512 | 10.0158 | 1.51261 | 0.00133999 | 3.58554e-05 | 1.12564e-05 | 3(Loss) | true |
| Glaze | 1992.03 | 0.184363 | 1166.02ms | 8051 | 30 | 1514.86 | 3854.37 | 0.20712 | 2.61429 | 11.5516 | 2.16271 | 0.00348611 | 8.28054e-06 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1935.45 | 0.044698 | 1180.19ms | 8051 | 4890 | 15375.3 | 3967.06 | 0.149132 | 2.65203 | 9.83356 | 1.48938 | 0.00237657 | 4.60002e-05 | 2.093e-05 | 5(Loss) | true |
