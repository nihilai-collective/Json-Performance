
----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 677.417 | 0.0220434 | 8265.29ms | 108313 | 2560 | 2.89233e+06 | 152484 | 0.0970986 | 7.51307 | 36.09 | 7.13946 | 0.010389 | 2.17433e-05 | 1.16921e-05 | 1(Win) | true |
| simdjson (ondemand) | 246.587 | 0.169465 | 5445.85ms | 108313 | 320 | 1.61262e+08 | 418901 | 0.270603 | 20.6039 | 99.1799 | 17.9011 | 0.0674151 | 6.11653e-05 | 2.83611e-05 | 2(Loss) | true |
