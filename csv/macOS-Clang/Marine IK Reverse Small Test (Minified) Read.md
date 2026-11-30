
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 668.66 | 0.0378586 | 671.387ms | 4604 | 320 | 1977.6 | 6566.44 | 0.0705744 | 1(Win) | true |
| Jsonifier (two-stage) | 565.96 | 0.151401 | 831.722ms | 4604 | 640 | 88295.5 | 7758 | 0.106516 | 2(Loss) | true |
| Glaze | 391.402 | 0.0640859 | 1167.93ms | 4604 | 4890 | 252730 | 11217.9 | 0.383005 | 3(Loss) | true |
| simdjson (ondemand) | 329.562 | 0.0706507 | 1345.49ms | 4604 | 40 | 3543.96 | 13322.9 | 0.00569164 | 4(Loss) | true |
