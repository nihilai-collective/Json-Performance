
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2545.45 | 0.343709 | 187.598ms | 4918 | 4890 | 196128 | 1842.57 | 0.0853764 | 1(Win) | true |
| simdjson (reflection) | 1864.12 | 0.319164 | 253.763ms | 4918 | 4890 | 315330 | 2516.02 | 2.2234 | 2(Loss) | true |
| Glaze | 1087.83 | 0.162239 | 416.452ms | 4604 | 2560 | 109772 | 4036.2 | 0.942424 | 3(Loss) | true |
