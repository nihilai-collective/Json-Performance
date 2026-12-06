
----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 965.495 | 0.0539659 | 1090.64ms | 3808 | 2560 | 10548.1 | 3761.38 | 0.368907 | 5.35124 | 21.6518 | 4.10058 | 0.00232272 | 9.73485e-05 | 6.5959e-05 | 1(Win) | true |
| simdjson (ondemand) | 553.627 | 0.146253 | 1388.15ms | 3808 | 30 | 2761.14 | 6559.63 | 0.0066065 | 9.53687 | 42.3729 | 8.47348 | 0.0095063 | 0.000140056 | 2.62605e-05 | 2(Loss) | true |
