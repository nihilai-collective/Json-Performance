
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 498.771 | 0.174774 | 1077.32ms | 4604 | 4890 | 1.15753e+06 | 8803.07 | 0.222597 | 4.94585 | 1(Win) | true |
| Jsonifier (two-stage) | 443.987 | 0.233272 | 1184.62ms | 4604 | 2560 | 1.36237e+06 | 9889.3 | 0.233593 | 5.55868 | 2(Loss) | true |
| Glaze | 156.588 | 0.0961216 | 3117.78ms | 4604 | 30 | 21793.1 | 28040 | 0.107105 | 15.792 | 3(Loss) | true |
| simdjson (ondemand) | 98.1337 | 0.282753 | 4776.26ms | 4604 | 320 | 5.12151e+06 | 44742.2 | 0.115111 | 25.2133 | 4(Loss) | true |
