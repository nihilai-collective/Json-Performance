
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 558.313 | 0.119971 | 788.026ms | 4604 | 4890 | 435286 | 7864.25 | 0.00839093 | 5.42889 | 1(Win) | true |
| Jsonifier (two-stage) | 484.199 | 0.110766 | 909.719ms | 4604 | 4890 | 493340 | 9068 | 0.0418987 | 6.26107 | 2(Loss) | true |
| simdjson (ondemand) | 316.537 | 0.0997763 | 1392.38ms | 4604 | 640 | 122590 | 13871.1 | 0.0529709 | 9.58848 | 3(Loss) | true |
| Glaze | 286.442 | 0.0418967 | 1539.99ms | 4604 | 4890 | 201682 | 15328.5 | 0.128969 | 10.5956 | 4(Loss) | true |
