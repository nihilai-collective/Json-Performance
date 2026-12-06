
----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1212.86 | 0.0680728 | 6637.39ms | 631514 | 640 | 7.31254e+07 | 496559 | 0.259549 | 4.18023 | 15.9485 | 3.0048 | 0.0191895 | 0.00263867 | 2.82407e-05 | 1(Win) | true |
| simdjson (ondemand) | 583.908 | 0.0929875 | 6671.07ms | 631514 | 320 | 2.94359e+08 | 1.03143e+06 | 0.10834 | 8.6549 | 37.6967 | 6.77787 | 0.0375503 | 0.00364394 | 3.45746e-05 | 2(Loss) | true |
