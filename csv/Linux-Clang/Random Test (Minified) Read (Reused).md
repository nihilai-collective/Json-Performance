
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1496.42 | 0.0423438 | 8006.39ms | 409725 | 640 | 7.82414e+06 | 261119 | 0.0832534 | 3.36824 | 15.6986 | 2.90905 | 0.00625508 | 0.00993671 | 2.38308e-05 | 1(Win) | true |
| simdjson (ondemand) | 1181.75 | 0.0516636 | 9798.75ms | 409725 | 640 | 1.8676e+07 | 330649 | 0.0199256 | 4.27208 | 18.0852 | 3.09358 | 0.0128153 | 0.0199552 | 3.67625e-05 | 2(Loss) | true |
