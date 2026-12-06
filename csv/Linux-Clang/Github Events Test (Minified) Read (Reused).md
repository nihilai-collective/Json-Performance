
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1652.84 | 0.177934 | 4326.33ms | 53331 | 80 | 239829 | 30771.5 | 0.0406056 | 3.0607 | 11.0336 | 2.08288 | 0.0102075 | 1.89852e-05 | 8.67225e-06 | 1(Win) | true |
| simdjson (ondemand) | 1204.81 | 0.0332022 | 5494.72ms | 53331 | 2560 | 502914 | 42214.3 | 0.0251857 | 4.23593 | 16.6269 | 2.98529 | 0.0153247 | 4.48555e-05 | 2.24131e-05 | 2(Loss) | true |
