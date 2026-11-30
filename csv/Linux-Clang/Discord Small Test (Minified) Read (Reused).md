
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1855.02 | 0.0558849 | 997.247ms | 4857 | 2560 | 4985.02 | 2497 | 0.144365 | 2.78222 | 11.5689 | 2.06794 | 0.00208518 | 2.53339e-05 | 1.9302e-06 | 1(Win) | true |
| simdjson (ondemand) | 1619.18 | 0.0829385 | 1029.18ms | 4857 | 4890 | 27527.5 | 2860.7 | 0.0302423 | 3.20592 | 13.1919 | 2.10871 | 0.00154096 | 3.74304e-05 | 7.07347e-06 | 2(Loss) | true |
