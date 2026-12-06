
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 813.145 | 0.0497259 | 818.475ms | 905 | 4890 | 1362.18 | 1061.4 | 0.0719729 | 6.5333 | 33.6431 | 5.48066 | 0.00267792 | 0.000140777 | 9.71653e-06 | 1(Win) | true |
| simdjson (ondemand) | 472.045 | 0.094336 | 895.536ms | 905 | 320 | 951.997 | 1828.38 | 0.331162 | 10.9791 | 50.1293 | 9.45304 | 0.0685808 | 6.56077e-05 | 2.07182e-05 | 2(Loss) | true |
