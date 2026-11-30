
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2435.29 | 0.263491 | 913.366ms | 4918 | 320 | 8240.57 | 1925.92 | 0.056921 | 2.16 | 7.05937 | 1.09902 | 0.000319617 | 6.48129e-05 | 6.98963e-06 | 1(Win) | true |
| simdjson (reflection) | 1845.43 | 0.0491859 | 971.959ms | 4918 | 4890 | 7641.42 | 2541.51 | 0.056142 | 2.82896 | 9.69561 | 0.822489 | 0.000741402 | 0.000114973 | 5.01476e-05 | 2(Loss) | true |
| Glaze | 1224.88 | 0.0684513 | 1085.77ms | 4604 | 2560 | 15413 | 3584.6 | 0.211439 | 4.24787 | 12.7055 | 1.0808 | 0.000657716 | 5.38764e-05 | 2.46898e-05 | 3(Loss) | true |
