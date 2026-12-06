
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1534.41 | 0.138351 | 355.047ms | 4857 | 160 | 2790.88 | 3018.75 | 0.330169 | 1.5971 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1193.33 | 0.460757 | 444.235ms | 4857 | 1280 | 409417 | 3881.56 | 4.02565 | 2.05874 | -(Loss) | false |
| Jsonifier (two-stage) | 1161.75 | 0.240542 | 458.226ms | 4857 | 4890 | 449784 | 3987.1 | 0.210751 | 2.11403 | 3(Loss) | true |
| simdjson (ondemand) | 863.391 | 0.223605 | 590.138ms | 4857 | 4890 | 703711 | 5364.89 | 0.080974 | 2.85088 | 4(Loss) | true |
