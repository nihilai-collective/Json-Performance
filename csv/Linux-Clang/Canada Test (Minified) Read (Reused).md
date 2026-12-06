
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1067.95 | 0.0635221 | 7437.14ms | 2251027 | 160 | 2.60872e+08 | 2.01015e+06 | 0.00802522 | 4.72858 | 24.6785 | 4.51459 | 0.0129784 | 0.0757633 | 0.000165241 | 1(Win) | true |
| simdjson (ondemand) | 956.045 | 0.107057 | 8165.58ms | 2251027 | 80 | 4.62301e+08 | 2.24544e+06 | 0.014032 | 5.30174 | 26.3462 | 4.22856 | 0.0113383 | 0.0758918 | 0.000571878 | 2(Loss) | true |
