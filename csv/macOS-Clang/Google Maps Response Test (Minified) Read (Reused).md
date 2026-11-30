
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2014.09 | 0.0351054 | 656.341ms | 11812 | 160 | 616.817 | 5592.99 | 0.495699 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.32 | 0.460177 | 892.838ms | 11812 | 80 | 113984 | 8202.6 | 0.274445 | 2(Loss) | true |
| Glaze | 862.349 | 1.46001 | 1135.53ms | 11812 | 80 | 2.90994e+06 | 13062.9 | 3.59754 | 3(Loss) | true |
| simdjson (ondemand) | 828.802 | 0.148203 | 1443.65ms | 11812 | 30 | 12172.6 | 13591.7 | 0.0811113 | 4(Loss) | true |
