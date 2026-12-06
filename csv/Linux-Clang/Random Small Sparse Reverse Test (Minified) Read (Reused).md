
----
### Random Small Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1871.87 | 0.0568108 | 1009.23ms | 5094 | 4890 | 10630.1 | 2595.28 | 0.0385663 | 2.80061 | 11.6767 | 2.06066 | 0.0044942 | 6.99729e-05 | 2.64957e-05 | 1(Win) | true |
| simdjson (ondemand) | 1520.95 | 0.0860438 | 1072.9ms | 5094 | 160 | 1208.5 | 3194.06 | 0.0129163 | 3.4314 | 13.5065 | 2.09423 | 0.00384398 | 2.45387e-05 | 1.22693e-06 | 2(Loss) | true |
