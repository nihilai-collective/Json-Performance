
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2187.4 | 0.129372 | 5498.37ms | 7351818 | 40 | 6.8782e+08 | 3.20528e+06 | 0.392207 | 1.13183 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.35 | 0.303219 | 5327.51ms | 7351818 | 40 | 3.85215e+09 | 3.23642e+06 | 1.10479 | 1.14277 | 2(Loss) | true |
| Glaze | 673.079 | 0.540847 | 7636.45ms | 7351818 | 30 | 9.52196e+10 | 1.04167e+07 | 0.127996 | 3.67828 | 3(Loss) | true |
| simdjson (ondemand) | 476.381 | 1.32785 | 10579.3ms | 7351818 | 40 | 1.52771e+12 | 1.47177e+07 | 0.397266 | 5.1971 | 4(Loss) | true |
