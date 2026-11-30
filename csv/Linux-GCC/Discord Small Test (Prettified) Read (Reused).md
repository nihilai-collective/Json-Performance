
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2678.77 | 0.059276 | 978.701ms | 6701 | 320 | 639.906 | 2385.64 | 0.0220019 | 1.957 | 8.18773 | 1.44113 | 0.0010754 | 2.1452e-05 | 3.73079e-06 | 1(Win) | true |
| simdjson (ondemand) | 2303.02 | 0.0342317 | 1020.94ms | 6701 | 640 | 577.457 | 2774.86 | 0.22871 | 2.27099 | 9.22549 | 1.52664 | 0.00104345 | 2.21515e-05 | 2.33174e-07 | 2(Loss) | true |
