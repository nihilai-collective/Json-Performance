
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1439.17 | 0.071239 | 122.899ms | 1811 | 30 | 21.9264 | 1200.07 | 0.00277755 | 1.68207 | 1(Win) | true |
| Glaze | 1144.06 | 0.0627603 | 156.675ms | 1811 | 30 | 26.9299 | 1509.63 | 0.0176612 | 2.12895 | 2(Loss) | true |
| simdjson (ondemand) | 389.23 | 0.22762 | 452.338ms | 1811 | 1280 | 130573 | 4437.23 | 0.419351 | 6.32388 | 3(Loss) | true |
| simdjson (reflection) | 370.812 | 0.311281 | 471.271ms | 1811 | 640 | 134528 | 4657.63 | 0.0355473 | 6.63939 | 4(Loss) | true |
