
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4381.75 | 0.128287 | 68.3317ms | 2889 | 320 | 208.215 | 628.781 | 0.0218629 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4372.28 | 0.0670825 | 69.6137ms | 2889 | 1280 | 228.722 | 630.144 | 0.104251 | 1(Tie) | true |
| simdjson (ondemand) | 3779.53 | 0.081659 | 77.9087ms | 2889 | 1280 | 453.564 | 728.971 | 0.0532359 | 3(Loss) | true |
| Glaze | 2007.31 | 0.269169 | 144.021ms | 2889 | 4890 | 66745.6 | 1372.56 | 0.89858 | 4(Loss) | true |
