
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2374.84 | 0.0756592 | 3489.98ms | 83958 | 4890 | 3.18191e+06 | 33715.4 | 0.239695 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.65 | 0.184592 | 3735.26ms | 83958 | 160 | 744544 | 36955 | 0.350446 | 2(Loss) | true |
| Glaze | 1783.04 | 0.465641 | 4734.55ms | 83958 | 30 | 1.31167e+06 | 44905.6 | 0.738433 | 3(Loss) | true |
| simdjson (ondemand) | 1116.2 | 0.113742 | 7437.66ms | 83958 | 640 | 4.26052e+06 | 71733 | 0.0897926 | 4(Loss) | true |
