
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 508.762 | 0.136858 | 1043.74ms | 4604 | 4890 | 682170 | 8630.2 | 0.969432 | 4.84978 | 1(Win) | true |
| Jsonifier (two-stage) | 461.816 | 0.127087 | 1147.68ms | 4604 | 40 | 5839.74 | 9507.5 | 0.653083 | 5.34188 | 2(Loss) | true |
| simdjson (ondemand) | 190.936 | 0.157536 | 2489.22ms | 4604 | 2560 | 3.35967e+06 | 22995.8 | 0.828156 | 12.9501 | 3(Loss) | true |
| Glaze | 151.386 | 0.366996 | 3049.32ms | 4604 | 320 | 3.62554e+06 | 29003.4 | 0.0140089 | 16.3384 | 4(Loss) | true |
