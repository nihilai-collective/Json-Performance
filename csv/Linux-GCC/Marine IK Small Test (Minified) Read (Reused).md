
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1095.64 | 0.0566365 | 1180.03ms | 4604 | 160 | 824.238 | 4007.46 | 0.0227648 | 4.75478 | 19.2617 | 3.61338 | 0.00150413 | 3.52954e-05 | 2.71503e-06 | 1(Win) | true |
| simdjson (ondemand) | 809.621 | 0.0744184 | 1331.06ms | 4604 | 640 | 10424.3 | 5423.17 | 0.0269315 | 6.39915 | 25.6608 | 4.63467 | 0.00403521 | 3.59742e-05 | 8.14509e-06 | 2(Loss) | true |
