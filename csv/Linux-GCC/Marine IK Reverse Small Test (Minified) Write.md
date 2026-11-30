
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2453.76 | 0.0761352 | 196.619ms | 4918 | 40 | 84.7122 | 1911.42 | 0.183008 | 0.99454 | 1(Win) | true |
| simdjson (reflection) | 1417.23 | 0.033999 | 335.991ms | 4918 | 80 | 101.278 | 3309.39 | 0.0487013 | 1.73236 | 2(Loss) | true |
| Glaze | 1036.35 | 0.119726 | 434.246ms | 4604 | 40 | 1029.19 | 4236.7 | 0.329358 | 2.37338 | 3(Loss) | true |
