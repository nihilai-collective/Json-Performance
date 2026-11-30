
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 943.18 | 0.116192 | 1285.42ms | 4604 | 40 | 1170.28 | 4655.23 | 0.0667263 | 5.51127 | 20.7743 | 4.38423 | 0.00421373 | 0.000195482 | 0.000119461 | 1(Win) | true |
| Jsonifier (two-stage) | 783.884 | 0.109617 | 1376.72ms | 4604 | 30 | 1130.94 | 5601.23 | 0.0214193 | 6.62272 | 24.977 | 4.86903 | 0.0055821 | 7.96409e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) | 743.63 | 0.0492667 | 1404.55ms | 4604 | 2560 | 21662.3 | 5904.44 | 0.0332597 | 6.92132 | 25.7966 | 4.8182 | 0.00437366 | 0.00014729 | 6.99969e-05 | 3(Loss) | true |
| Glaze | 739.782 | 0.0761532 | 1399.45ms | 4604 | 640 | 13074.3 | 5935.15 | 0.0883517 | 6.87574 | 28.7777 | 5.76244 | 0.0052132 | 4.7513e-05 | 6.4482e-06 | 4(Loss) | true |
| simdjson (ondemand) | 554.874 | 0.217591 | 1623.02ms | 4604 | 40 | 11858.3 | 7913 | 0.0720853 | 9.32814 | 33.3968 | 6.62899 | 0.00778128 | 8.14509e-05 | 4.34405e-05 | 5(Loss) | true |
