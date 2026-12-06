
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1643.23 | 0.0683021 | 8600.7ms | 461466 | 320 | 1.07077e+07 | 267818 | 0.0110487 | 3.06801 | 15.8126 | 2.82376 | 0.00455789 | 0.0171341 | 5.10601e-06 | 1(Win) | true |
| simdjson (ondemand) | 1266.51 | 0.194426 | 5321.45ms | 461466 | 80 | 3.6514e+07 | 347480 | 0.00949785 | 3.98 | 17.0806 | 3.02241 | 0.0088798 | 0.0292357 | 7.23239e-06 | 2(Loss) | true |
