
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1151.97 | 0.0772923 | 111.995ms | 1313 | 320 | 225.874 | 1086.98 | 0.0713492 | 1(Win) | true |
| Glaze | 717.886 | 0.106562 | 182.027ms | 1313 | 4890 | 16894.1 | 1744.25 | 0.188097 | 2(Loss) | true |
| simdjson (ondemand) | 307.676 | 0.0652863 | 412.256ms | 1313 | 80 | 564.777 | 4069.79 | 0.0254862 | 3(Loss) | true |
