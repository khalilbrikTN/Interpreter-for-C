"use client";

import { useState } from "react";
import Head from "next/head";

const DEFAULT_CODE = `Program test {
    int x;
    int y;
    float z;
    x = 10;
    y = 20;
    z = 1.5;
    while (x < y) {
        x = x + 1;
        z = z + 1.0;
        write x, z;
    }
}`;

export default function Home() {
  const [code, setCode] = useState(DEFAULT_CODE);
  const [output, setOutput] = useState("");
  const [error, setError] = useState("");
  const [isRunning, setIsRunning] = useState(false);

  const handleRun = async () => {
    setIsRunning(true);
    setOutput("");
    setError("");

    try {
      const response = await fetch("/api/run", {
        method: "POST",
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify({ code }),
      });

      const data = await response.json();
      
      if (response.ok) {
        setOutput(data.output || "");
        setError(data.error || "");
      } else {
        setError(data.error || "Failed to execute code");
      }
    } catch (err) {
      setError(err.message || "An unexpected error occurred");
    } finally {
      setIsRunning(false);
    }
  };

  return (
    <>
      <Head>
        <title>C- Interpreter | Web Environment</title>
        <meta name="description" content="A premium web environment for the C- language interpreter." />
      </Head>
      
      <header className="header">
        <h1>C- Interpreter</h1>
        <p>Interactive web environment for executing C- programs</p>
      </header>

      <main className="main-container">
        <section className="editor-section">
          <div className="section-header">
            <div className="section-title">
              <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round"><polyline points="16 18 22 12 16 6"></polyline><polyline points="8 6 2 12 8 18"></polyline></svg>
              Source Code
            </div>
            <button 
              className="run-button" 
              onClick={handleRun} 
              disabled={isRunning || !code.trim()}
            >
              {isRunning ? (
                <><span className="loader"></span> Running...</>
              ) : (
                <><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round"><polygon points="5 3 19 12 5 21 5 3"></polygon></svg> Run Code</>
              )}
            </button>
          </div>
          <textarea
            className="editor-textarea"
            value={code}
            onChange={(e) => setCode(e.target.value)}
            spellCheck="false"
            placeholder="Write your C- code here..."
          />
        </section>

        <section className="output-section">
          <div className="section-header">
            <div className="section-title">
              <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round"><rect x="4" y="4" width="16" height="16" rx="2" ry="2"></rect><rect x="9" y="9" width="6" height="6"></rect><line x1="9" y1="1" x2="9" y2="4"></line><line x1="15" y1="1" x2="15" y2="4"></line><line x1="9" y1="20" x2="9" y2="23"></line><line x1="15" y1="20" x2="15" y2="23"></line><line x1="20" y1="9" x2="23" y2="9"></line><line x1="20" y1="14" x2="23" y2="14"></line><line x1="1" y1="9" x2="4" y2="9"></line><line x1="1" y1="14" x2="4" y2="14"></line></svg>
              Terminal Output
            </div>
          </div>
          <div className="terminal-output">
            {!output && !error && !isRunning && (
              <div className="placeholder">Run your code to see the output here.</div>
            )}
            {output && <div>{output}</div>}
            {error && <div className="error">{error}</div>}
          </div>
        </section>
      </main>
    </>
  );
}
