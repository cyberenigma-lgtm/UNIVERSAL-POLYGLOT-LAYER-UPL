'use strict';
const vscode = require('vscode');
const cp = require('child_process');
const path = require('path');
const fs = require('fs');

let lspProc = null;
let lspBuf = Buffer.alloc(0);
let reqId = 1;
let diagCollection = null;

function resolveBin(cfgKey, exeName) {
  const cfg = vscode.workspace.getConfiguration('upl');
  const explicit = (cfg.get(cfgKey) || '').trim();
  if (explicit && fs.existsSync(explicit)) return explicit;
  const ws = (vscode.workspace.workspaceFolders || []);
  for (const f of ws) {
    const p = path.join(f.uri.fsPath, 'bin', exeName);
    if (fs.existsSync(p)) return p;
  }
  if (process.env.UPL_HOME) {
    const p = path.join(process.env.UPL_HOME, 'bin', exeName);
    if (fs.existsSync(p)) return p;
  }
  return exeName;
}

function lspSend(obj) {
  if (!lspProc || !lspProc.stdin || lspProc.killed) return;
  const body = Buffer.from(JSON.stringify(obj), 'utf8');
  const hdr = Buffer.from(`Content-Length: ${body.length}\r\n\r\n`, 'ascii');
  try { lspProc.stdin.write(Buffer.concat([hdr, body])); } catch (_) {}
}

function handleLspMessage(msg) {
  if (msg.method === 'textDocument/publishDiagnostics' && msg.params && msg.params.uri) {
    const uri = vscode.Uri.parse(msg.params.uri);
    const list = (msg.params.diagnostics || []).map((d) => {
      const s = d.range.start;
      const e = d.range.end;
      const range = new vscode.Range(s.line, s.character, e.line, Math.max(e.character, s.character + 1));
      const sev = d.severity === 1 ? vscode.DiagnosticSeverity.Error : vscode.DiagnosticSeverity.Warning;
      const diag = new vscode.Diagnostic(range, d.message, sev);
      diag.source = d.source || 'uplc-sema';
      return diag;
    });
    diagCollection.set(uri, list);
  }
}

function onLspData(chunk) {
  lspBuf = Buffer.concat([lspBuf, chunk]);
  for (;;) {
    const sep = lspBuf.indexOf('\r\n\r\n');
    if (sep === -1) break;
    const hdrTxt = lspBuf.slice(0, sep).toString('ascii');
    const m = /Content-Length:\s*(\d+)/i.exec(hdrTxt);
    if (!m) { lspBuf = lspBuf.slice(sep + 4); continue; }
    const len = parseInt(m[1], 10);
    if (lspBuf.length < sep + 4 + len) break;
    const raw = lspBuf.slice(sep + 4, sep + 4 + len).toString('utf8');
    lspBuf = lspBuf.slice(sep + 4 + len);
    try { handleLspMessage(JSON.parse(raw)); } catch (_) {}
  }
}

function startLsp() {
  const lspBin = resolveBin('lspPath', 'upl_lsp.exe');
  if (!fs.existsSync(lspBin)) return;
  try {
    lspProc = cp.spawn(lspBin, [], { stdio: ['pipe', 'pipe', 'ignore'] });
    lspProc.stdout.on('data', onLspData);
    lspProc.on('exit', () => { lspProc = null; });
    lspSend({ jsonrpc: '2.0', id: reqId++, method: 'initialize', params: { capabilities: {} } });
  } catch (_) { lspProc = null; }
}

function notifyDoc(doc) {
  if (!doc || doc.languageId !== 'upl' || !lspProc) return;
  lspSend({
    jsonrpc: '2.0',
    method: 'textDocument/didOpen',
    params: {
      textDocument: {
        uri: doc.uri.toString(),
        languageId: 'upl',
        version: doc.version,
        text: doc.getText()
      }
    }
  });
}

function runInTerminal(cmd) {
  const term = vscode.window.activeTerminal || vscode.window.createTerminal('UPL+');
  term.show(true);
  term.sendText(cmd);
}

function activate(context) {
  diagCollection = vscode.languages.createDiagnosticCollection('upl');
  context.subscriptions.push(diagCollection);
  startLsp();

  context.subscriptions.push(
    vscode.workspace.onDidOpenTextDocument(notifyDoc),
    vscode.workspace.onDidSaveTextDocument(notifyDoc),
    vscode.workspace.onDidChangeTextDocument((e) => notifyDoc(e.document)),
    vscode.commands.registerCommand('upl.check', () => {
      const ed = vscode.window.activeTextEditor;
      if (!ed) return;
      const uplc = resolveBin('compilerPath', 'uplc.exe');
      runInTerminal(`"${uplc}" check "${ed.document.fileName}"`);
    }),
    vscode.commands.registerCommand('upl.run', () => {
      const ed = vscode.window.activeTextEditor;
      if (!ed) return;
      const uplc = resolveBin('compilerPath', 'uplc.exe');
      runInTerminal(`"${uplc}" run "${ed.document.fileName}"`);
    }),
    vscode.commands.registerCommand('upl.emitHeader', () => {
      const ed = vscode.window.activeTextEditor;
      if (!ed) return;
      const uplc = resolveBin('compilerPath', 'uplc.exe');
      runInTerminal(`"${uplc}" --emit-header "${ed.document.fileName}"`);
    }),
    vscode.commands.registerCommand('upl.newProject', async () => {
      const name = await vscode.window.showInputBox({ prompt: 'Nombre del nuevo proyecto UPL+', value: 'mi_proyecto_upl' });
      if (!name) return;
      const uplc = resolveBin('compilerPath', 'uplc.exe');
      runInTerminal(`"${uplc}" new "${name}"`);
    })
  );

  (vscode.workspace.textDocuments || []).forEach(notifyDoc);
}

function deactivate() {
  if (lspProc && !lspProc.killed) {
    lspSend({ jsonrpc: '2.0', id: reqId++, method: 'shutdown' });
    lspSend({ jsonrpc: '2.0', method: 'exit' });
    try { lspProc.kill(); } catch (_) {}
  }
}

module.exports = { activate, deactivate };

