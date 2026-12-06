
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2883.57 | 0.0651937 | 111.996ms | 3370 | 160 | 84.4755 | 1114.55 | 0.0763222 | 0.837882 | 1(Win) | true |
| Jsonifier (two-stage) | 2569.59 | 0.0593584 | 127.704ms | 3370 | 80 | 44.0948 | 1250.74 | 0.145125 | 0.94161 | 2(Loss) | true |
| simdjson (reflection) | 2442.78 | 0.0996913 | 136.052ms | 3370 | 30 | 51.6092 | 1315.67 | 0.126518 | 0.992641 | 3(Loss) | true |
| simdjson (ondemand) | 2231.09 | 0.260147 | 146.772ms | 3370 | 30 | 421.293 | 1440.5 | 0.0462588 | 1.08859 | 4(Loss) | true |
| Glaze | 2162.92 | 0.0806914 | 152.466ms | 3370 | 30 | 43.1276 | 1485.9 | 0.110043 | 1.12279 | 5(Loss) | true |
