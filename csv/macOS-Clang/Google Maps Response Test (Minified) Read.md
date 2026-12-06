
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1433.11 | 1.45351 | 694.919ms | 11812 | 80 | 1.04428e+06 | 7860.41 | 2.22134 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1422.16 | 0.0647774 | 802.928ms | 11812 | 40 | 1053.07 | 7920.9 | 0.0176779 | 1(Tie) | true |
| Glaze | 1039.93 | 0.194235 | 1251.52ms | 11812 | 40 | 17707.4 | 10832.3 | 1.47379 | 3(Loss) | true |
| simdjson (ondemand) | 822.512 | 0.046816 | 1385.4ms | 11812 | 160 | 6577.65 | 13695.6 | 0.127615 | 4(Loss) | true |
