
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2684.4 | 0.283959 | 1057.55ms | 8051 | 640 | 42218 | 2860.25 | 0.0126175 | 1.90883 | 8.54987 | 1.666 | 0.00200557 | 2.94994e-05 | 6.98671e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2112.9 | 0.0850799 | 1101.71ms | 8051 | 4890 | 46741.6 | 3633.88 | 0.0704603 | 2.41488 | 10.8763 | 1.75258 | 0.00157953 | 6.50251e-05 | 2.64673e-05 | 2(Loss) | true |
| Glaze | 1636.03 | 0.130587 | 1207.38ms | 8051 | 1280 | 48075.9 | 4693.1 | 0.0757853 | 3.11737 | 13.214 | 2.57546 | 0.00297178 | 5.64759e-05 | 1.60112e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1288.41 | 0.0751097 | 1336.83ms | 8051 | 4890 | 97969.6 | 5959.3 | 0.0370968 | 3.93453 | 14.8553 | 2.42678 | 0.00335372 | 7.06386e-05 | 3.08107e-05 | 4(Loss) | true |
