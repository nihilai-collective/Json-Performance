
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 406.297 | 0.193053 | 1116.75ms | 4604 | 30 | 13057.5 | 10806.7 | 0.0308356 | 6.07627 | 1(Win) | true |
| Jsonifier (two-stage) | 353.111 | 0.954508 | 1249.2ms | 4604 | 320 | 4.50772e+06 | 12434.4 | 0.125818 | 6.99352 | 2(Loss) | true |
| Glaze | 138.222 | 0.090964 | 3219.57ms | 4604 | 4890 | 4.08288e+06 | 31765.8 | 0.371808 | 17.8931 | 3(Loss) | true |
| simdjson (ondemand) | 88.1615 | 0.536654 | 4972.05ms | 4604 | 160 | 1.14294e+07 | 49803.1 | 0.221632 | 28.0628 | 4(Loss) | true |
