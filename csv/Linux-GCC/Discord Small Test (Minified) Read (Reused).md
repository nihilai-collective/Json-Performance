
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2107.57 | 0.0769376 | 959.483ms | 4857 | 320 | 914.952 | 2197.79 | 0.0284458 | 2.46385 | 10.4334 | 1.87029 | 0.000994698 | 2.44492e-05 | 6.43401e-07 | 1(Win) | true |
| simdjson (ondemand) | 1632.83 | 0.0488567 | 1020.43ms | 4857 | 4890 | 9393.19 | 2836.8 | 0.317455 | 3.18517 | 12.2938 | 2.12889 | 0.00210415 | 4.02935e-05 | 4.96827e-06 | 2(Loss) | true |
