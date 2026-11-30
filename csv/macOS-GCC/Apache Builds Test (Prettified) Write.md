
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12148.4 | 0.741126 | 1039.45ms | 136037 | 320 | 2.00452e+06 | 10679.2 | 2.02537 | 1(Win) | true |
| Glaze | 4250.81 | 0.426512 | 3157.32ms | 136076 | 320 | 5.42541e+06 | 30528.8 | 1.77854 | 2(Loss) | true |
| simdjson (reflection) | 354.754 | 0.233865 | 9484.06ms | 136037 | 640 | 4.68134e+08 | 365704 | 0.0254916 | 3(Loss) | true |
