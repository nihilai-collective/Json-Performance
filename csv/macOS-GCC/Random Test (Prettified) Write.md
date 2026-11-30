
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15506.1 | 0.182584 | 5195.48ms | 837491 | 4890 | 4.32505e+07 | 51508.4 | 0.317466 | 1(Win) | true |
| Glaze | 2738.88 | 0.18576 | 8101.93ms | 837491 | 80 | 2.34752e+07 | 291613 | 0.236487 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 356.333 | 0.08285 | 7417.41ms | 837491 | 40 | 1.37941e+08 | 2.24143e+06 | 7.35201 | -(Loss) | false |
