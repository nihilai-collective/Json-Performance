
----
### Random Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 966.036 | 0.0584175 | 5815.92ms | 409725 | 160 | 8.93315e+06 | 404482 | 0.0118097 | 5.22816 | 25.3379 | 5.11692 | 0.010118 | 0.00937672 | 0.000137104 | 1(Win) | true |
| simdjson (ondemand) | 507.009 | 0.0513427 | 5201.86ms | 409725 | 320 | 5.01027e+07 | 770686 | 0.0269309 | 9.97634 | 47.5932 | 8.60753 | 0.0267536 | 0.0232229 | 2.63439e-05 | 2(Loss) | true |
