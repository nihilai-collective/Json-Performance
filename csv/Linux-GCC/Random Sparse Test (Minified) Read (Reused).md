
----
### Random Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3167.75 | 0.0465197 | 7626.71ms | 409725 | 320 | 1.05368e+06 | 123351 | 0.0101373 | 1.59507 | 7.98539 | 1.41125 | 0.00381414 | 0.000246667 | 2.2538e-05 | 1(Win) | true |
| simdjson (ondemand) | 2318.22 | 0.036045 | 9956.16ms | 409725 | 2560 | 9.44944e+06 | 168554 | 0.0709738 | 2.17968 | 9.70596 | 1.59022 | 0.00503583 | 0.00167134 | 7.32198e-06 | 2(Loss) | true |
