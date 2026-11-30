
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2843.62 | 0.0498918 | 941.8ms | 5094 | 4890 | 3552.58 | 1708.39 | 0.0694993 | 1.84796 | 8.59403 | 1.44857 | 0.00123326 | 3.09117e-05 | 8.75162e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1788.08 | 0.047152 | 1048.11ms | 5094 | 4890 | 8025.11 | 2716.88 | 0.11115 | 2.91443 | 13.5124 | 2.06792 | 0.00198285 | 6.79255e-05 | 2.40469e-05 | 2(Loss) | true |
| Glaze | 1569.12 | 0.0690426 | 1081.7ms | 5094 | 2560 | 11697.2 | 3096.01 | 0.0145117 | 3.31001 | 14.1883 | 2.60738 | 0.00473635 | 3.46609e-05 | 1.13491e-05 | 3(Loss) | true |
| simdjson (reflection) | 1473.61 | 0.0832694 | 1125.06ms | 5094 | 80 | 602.855 | 3296.68 | 0.0310823 | 3.54007 | 14.9639 | 2.35041 | 0.00232872 | 3.6808e-05 | 4.90773e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1298.63 | 0.127744 | 1156.63ms | 5094 | 30 | 685.085 | 3740.87 | 0.201862 | 4.01119 | 14.6425 | 2.30644 | 0.00355974 | 0.000104698 | 7.19801e-05 | 5(Loss) | true |
