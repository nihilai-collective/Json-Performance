
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 633.288 | 0.0936448 | 702.067ms | 4604 | 4890 | 206132 | 6933.2 | 0.0533026 | 1(Win) | true |
| Jsonifier (two-stage) | 537.604 | 0.124022 | 848.586ms | 4604 | 2560 | 262656 | 8167.2 | 0.122591 | 2(Loss) | true |
| simdjson (reflection) | 533.061 | 0.378282 | 831.793ms | 4604 | 320 | 310669 | 8236.8 | 0.155642 | 3(Loss) | true |
| Glaze | 453.305 | 0.250024 | 980.728ms | 4604 | 640 | 375347 | 9686 | 0.0123906 | 4(Loss) | true |
| simdjson (ondemand) | 391.441 | 0.249521 | 1129.28ms | 4604 | 640 | 501340 | 11216.8 | 0.156662 | 5(Loss) | true |
