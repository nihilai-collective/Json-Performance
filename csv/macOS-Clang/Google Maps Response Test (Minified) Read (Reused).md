
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1819.33 | 0.0827187 | 675.223ms | 11812 | 30 | 786.961 | 6191.73 | 0.157446 | 1(Win) | true |
| Jsonifier (two-stage) | 1475.74 | 0.0834887 | 792.628ms | 11812 | 40 | 1624.57 | 7633.3 | 0.145189 | 2(Loss) | true |
| Glaze | 913.853 | 0.217742 | 1251.7ms | 11812 | 4890 | 3.5228e+06 | 12326.7 | 2.28568 | 3(Loss) | true |
| simdjson (ondemand) | 866.159 | 0.105084 | 1392.01ms | 11812 | 30 | 5603.36 | 13005.5 | 0.0641167 | 4(Loss) | true |
