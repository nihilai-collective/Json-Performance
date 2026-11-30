
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12413 | 0.176347 | 768.025ms | 5094 | 4890 | 2329.22 | 391.366 | 0.217269 | 0.450219 | 1.77601 | 0.266588 | 0.000465522 | 5.33528e-05 | 1.89485e-05 | 1(Win) | true |
| Glaze | 3544.96 | 0.146651 | 876.349ms | 5094 | 4890 | 19750.2 | 1370.4 | 0.2355 | 1.4632 | 5.8881 | 0.905968 | 0.000208112 | 7.73194e-05 | 2.22404e-05 | 2(Loss) | true |
