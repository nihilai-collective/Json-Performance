
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1754.52 | 0.116332 | 3654.91ms | 53331 | 2560 | 2.91129e+06 | 28988.3 | 0.128467 | 2.87399 | 8.53227 | 1.71396 | 0.0126219 | 0.00015643 | 6.0801e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1442.27 | 0.133635 | 4275.85ms | 53331 | 2560 | 5.68516e+06 | 35264 | 0.195373 | 3.4909 | 11.3704 | 1.95887 | 0.0161778 | 0.000328418 | 0.000146381 | 2(Loss) | true |
| Glaze | 1412.4 | 0.0770326 | 4339.87ms | 53331 | 2560 | 1.96985e+06 | 36009.9 | 0.0544627 | 3.54724 | 11.6631 | 2.23875 | 0.0228528 | 0.000177957 | 8.53455e-05 | 3(Loss) | true |
| simdjson (ondemand) | 945.957 | 0.0750874 | 6107.36ms | 53331 | 4890 | 7.97003e+06 | 53766.1 | 0.0148615 | 5.30655 | 15.5411 | 2.75998 | 0.0145331 | 0.000498346 | 0.000259287 | 4(Loss) | true |
