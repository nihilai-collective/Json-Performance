
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2128.1 | 3.32742 | 73.1482ms | 1313 | 640 | 245324 | 588.4 | 1.03022 | 1(Win) | true |
| simdjson (reflection) | 1944.37 | 2.13709 | 70.4461ms | 1313 | 1280 | 242452 | 644 | 2.09258 | 2(Loss) | true |
| Glaze | 881.723 | 0.781341 | 158.04ms | 1313 | 4890 | 602083 | 1420.15 | 1.13556 | 3(Loss) | true |
