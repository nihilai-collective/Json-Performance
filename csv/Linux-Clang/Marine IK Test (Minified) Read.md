
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7434.53 | 0.0604952 | 6250.98ms | 1834197 | 1280 | 2.5932e+07 | 235284 | 0.0482811 | 0.686499 | 3.00091 | 0.221873 | 0.00644135 | 0.037716 | 2.92959e-06 | 1(Win) | true |
| simdjson (stage-1) | 6934.69 | 0.0312739 | 6662.82ms | 1834197 | 1280 | 7.96546e+06 | 252243 | 0.0445252 | 0.734169 | 3.08886 | 0.152979 | 0.00438799 | 0.0376566 | 2.13522e-06 | 2(Loss) | true |
