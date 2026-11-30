
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 963.105 | 0.118525 | 1290.6ms | 4604 | 4890 | 142776 | 4558.92 | 0.151879 | 5.288 | 21.4609 | 4.5517 | 0.0049706 | 0.000105137 | 4.1797e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 783.436 | 0.175511 | 1394.81ms | 4604 | 2560 | 247691 | 5604.44 | 0.0925237 | 6.47669 | 26.7493 | 5.21807 | 0.00548911 | 0.000120734 | 4.73433e-05 | 2(Loss) | true |
| Glaze | 747.03 | 0.0706141 | 1427.68ms | 4604 | 4890 | 84233.9 | 5877.57 | 0.251095 | 6.80738 | 29.7917 | 5.95201 | 0.00516093 | 9.75856e-05 | 3.39351e-05 | 3(Loss) | true |
| simdjson (ondemand) | 551.354 | 0.0787497 | 1635.13ms | 4604 | 4890 | 192317 | 7963.52 | 0.0974544 | 9.18082 | 37.6214 | 6.54282 | 0.00660451 | 0.000119617 | 4.65941e-05 | 4(Loss) | true |
