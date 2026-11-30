
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2136.89 | 1.87827 | 195.881ms | 3370 | 320 | 255364 | 1504 | 1.7316 | 1(Win) | true |
| Jsonifier (two-stage) | 2006.67 | 1.81278 | 213.557ms | 3370 | 320 | 269743 | 1601.6 | 4.21053 | 2(Loss) | true |
| Jsonifier | 1724.56 | 0.557439 | 208.319ms | 3370 | 2560 | 276274 | 1863.6 | 0.92504 | 3(Loss) | true |
| simdjson (ondemand) | 1604.37 | 0.777552 | 238.106ms | 3370 | 40 | 9704.37 | 2003.2 | 0.320513 | 4(Loss) | true |
| simdjson (reflection) | 1574.12 | 0.478921 | 253.118ms | 3370 | 2560 | 244766 | 2041.7 | 0.102961 | 5(Loss) | true |
