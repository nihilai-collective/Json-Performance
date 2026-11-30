
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17300.7 | 0.0711734 | 1346.44ms | 108313 | 4890 | 88303.5 | 5970.59 | 0.0262919 | 0.293535 | 1.40369 | 0.192055 | 0.000188498 | 9.88387e-06 | 5.7283e-06 | 1(Win) | true |
| Glaze | 4736.36 | 0.0849834 | 2925.58ms | 108313 | 4890 | 1.67976e+06 | 21809 | 0.0333053 | 1.06809 | 3.21806 | 0.400866 | 0.000272283 | 1.23213e-05 | 6.37024e-06 | 2(Loss) | true |
