
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 36304.8 | 0.456681 | 358.402ms | 136037 | 320 | 85224.3 | 3573.5 | 0.282101 | 0.067706 | 1(Win) | true |
| Glaze | 6286.76 | 0.210174 | 2070.57ms | 136076 | 320 | 602306 | 20642.1 | 0.0616078 | 0.393334 | 2(Loss) | true |
| simdjson (reflection) | 641.58 | 0.100664 | 5168.54ms | 136037 | 320 | 1.32591e+07 | 202212 | 0.00778484 | 3.85804 | 3(Loss) | true |
