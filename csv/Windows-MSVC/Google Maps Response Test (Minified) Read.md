
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1343.45 | 0.178891 | 854.266ms | 11812 | 40 | 9000 | 8385 | 0.0994827 | 2.25623 | 1(Win) | true |
| Jsonifier (two-stage) | 1107.51 | 0.173994 | 1030.46ms | 11812 | 160 | 50111.6 | 10171.2 | 0.0368822 | 2.73868 | 2(Loss) | true |
| Glaze | 944.326 | 0.0785357 | 1197.19ms | 11812 | 4890 | 429187 | 11928.9 | 0.0799093 | 3.2101 | 3(Loss) | true |
| simdjson (ondemand) | 602.693 | 0.134693 | 1874.84ms | 11812 | 1280 | 811252 | 18690.8 | 0.191905 | 5.03642 | 4(Loss) | true |
