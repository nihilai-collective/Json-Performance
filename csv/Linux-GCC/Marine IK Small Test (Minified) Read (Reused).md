
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1010.73 | 0.0526451 | 1247.79ms | 4604 | 4890 | 25575.5 | 4344.1 | 0.0823486 | 5.12566 | 19.1796 | 4.06299 | 0.00551552 | 0.000140893 | 7.04464e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 811.908 | 0.0940455 | 1353.85ms | 4604 | 1280 | 33108.8 | 5407.9 | 0.0719926 | 6.34683 | 24.3017 | 4.68332 | 0.0051869 | 0.000126588 | 5.9561e-05 | 2(Loss) | true |
| Glaze | 764.548 | 0.0417299 | 1382.07ms | 4604 | 2560 | 14702.7 | 5742.9 | 0.0623509 | 6.74797 | 28.0198 | 5.6073 | 0.00625229 | 9.562e-05 | 4.07255e-05 | 3(Loss) | true |
| simdjson (reflection) | 745.672 | 0.154507 | 1405.53ms | 4604 | 30 | 2483.1 | 5888.27 | 0.267914 | 6.95828 | 26.0452 | 4.89444 | 0.00257023 | 0.000202722 | 0.000123081 | 4(Loss) | true |
| simdjson (ondemand) | 569.859 | 0.16059 | 1594.47ms | 4604 | 160 | 24495.9 | 7704.91 | 0.0128149 | 9.07174 | 33.56 | 6.66595 | 0.00625136 | 5.15856e-05 | 4.07255e-06 | 5(Loss) | true |
